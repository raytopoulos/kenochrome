// Copyright 2026 George Raftopoulos
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

// The page's <script> elements, run by the program's own handlers instead of
// V8. Blink's ScriptLoader calls RunScript() where a browser would start the
// script (engine/patches/src.patch).

#include <functional>
#include <map>
#include <memory>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "base/files/file_path.h"
#include "base/logging.h"
#include "base/no_destructor.h"
#include "base/strings/string_util.h"
#include "kenochrome/api/KenoApi.h"
#include "kenochrome/api/keno_api_access.h"
#include "kenochrome/api/keno_api_internal.h"
#include "kenochrome/api/keno_page.h"
#include "net/base/filename_util.h"
#include "third_party/blink/public/mojom/fetch/fetch_api_request.mojom-blink.h"
#include "third_party/blink/public/web/web_document.h"
#include "third_party/blink/public/web/web_local_frame.h"
#include "third_party/blink/renderer/core/dom/document.h"
#include "third_party/blink/renderer/core/execution_context/execution_context.h"
#include "third_party/blink/renderer/core/html/html_script_element.h"
#include "third_party/blink/renderer/core/loader/render_blocking_resource_manager.h"
#include "third_party/blink/renderer/core/script/script_loader.h"
#include "third_party/blink/renderer/core/svg/svg_script_element.h"
#include "third_party/blink/renderer/platform/loader/fetch/fetch_parameters.h"
#include "third_party/blink/renderer/platform/loader/fetch/raw_resource.h"
#include "third_party/blink/renderer/platform/loader/fetch/resource_fetcher.h"
#include "third_party/blink/renderer/platform/loader/fetch/resource_loader_options.h"
#include "url/gurl.h"

namespace keno {

namespace internal {

namespace {

// Shared, so that a handler can replace itself while it runs.
using Handlers = std::map<std::string, std::shared_ptr<ScriptHandler>>;

Handlers& AllHandlers() {
  static base::NoDestructor<Handlers> handlers;
  return *handlers;
}

std::shared_ptr<ScriptHandler> FindHandler(std::string_view match) {
  auto it = AllHandlers().find(base::ToLowerASCII(match));
  return it == AllHandlers().end() ? nullptr : it->second;
}

blink::Element& ToElement(blink::ScriptElementBase& script) {
  if (script.GetScriptElementType() ==
      blink::ScriptElementBase::Type::kHTMLScriptElement) {
    return static_cast<blink::HTMLScriptElement&>(script);
  }
  return static_cast<blink::SVGScriptElement&>(script);
}

blink::ScriptElementBase* ToScript(blink::Element* element) {
  if (auto* html = blink::DynamicTo<blink::HTMLScriptElement>(element)) {
    return html;
  }
  return blink::DynamicTo<blink::SVGScriptElement>(element);
}

GURL SourceUrl(const blink::ScriptElementBase& script) {
  return GURL(
      script.GetDocument().CompleteURL(script.SourceAttributeValue()));
}

std::shared_ptr<ScriptHandler> HandlerFor(
    const blink::ScriptElementBase& script) {
  std::string type = ToStd(script.TypeAttributeValue());
  // A leading dot would be an extension.
  if (!type.empty() && type[0] != '.') {
    std::string_view trimmed =
        base::TrimWhitespaceASCII(type, base::TRIM_ALL);
    if (auto handler = FindHandler(trimmed)) {
      return handler;
    }
  }
  if (!script.HasSourceAttribute()) {
    return nullptr;
  }
  std::string name = SourceUrl(script).ExtractFileName();
  size_t dot = name.rfind('.');
  return dot == std::string::npos ? nullptr : FindHandler(name.substr(dot));
}

void CallHandler(blink::ScriptElementBase& script,
                 const std::shared_ptr<ScriptHandler>& handler,
                 Owner owner) {
  std::string path;
  if (script.HasSourceAttribute()) {
    base::FilePath file;
    if (net::FileURLToFilePath(SourceUrl(script), &file)) {
      path = file.AsUTF8Unsafe();
    }
  }
  ScopedOwner scoped_owner(owner);
  (*handler)(Access::ToScript(&ToElement(script), std::move(path)));
}

// Blink's hook. True if the script is ours.
bool RunScript(blink::ScriptElementBase& script, bool parser_inserted) {
  // Frames inside the page have no Page: their scripts don't run.
  Page* page = Page::ForWindow(script.GetDocument().domWindow());
  if (!page) {
    return false;
  }
  std::shared_ptr<ScriptHandler> handler = HandlerFor(script);
  if (!handler) {
    // Without `src` it may well be data for the program, such as JSON.
    if (script.HasSourceAttribute()) {
      LOG(WARNING) << "kenochrome: no handler for <script src=\""
                   << ToStd(script.SourceAttributeValue())
                   << "\">; see keno::scripts::handle().";
    }
    return false;
  }
  if (parser_inserted && script.HasSourceAttribute() &&
      script.DeferAttributeValue() && !script.AsyncAttributeValue()) {
    page->deferred_scripts.emplace_back(&ToElement(script));
    return true;
  }
  CallHandler(script, handler, page->owner());
  return true;
}

}  // namespace

void BeginPage(blink::WebLocalFrame* frame,
               const void* owner,
               bool hide_until_ready) {
  blink::WebDocument web_document = frame->GetDocument();
  blink::Document* document = web_document;
  if (!document || !document->domWindow()) {
    return;
  }
  blink::ScriptLoader::SetEmbedderHandler(&RunScript);
  Owner page_owner = reinterpret_cast<Owner>(owner);
  Page::Create(page_owner, document->domWindow());
  if (hide_until_ready) {
    Page::Get(page_owner)->HidePage();
  }
}

void RunDeferredScripts(Owner owner) {
  Page* page = Page::Get(owner);
  if (!page) {
    return;
  }
  std::vector<blink::Persistent<blink::Element>> elements;
  elements.swap(page->deferred_scripts);
  for (const auto& element : elements) {
    blink::ScriptElementBase* script = ToScript(element.Get());
    if (auto handler = HandlerFor(*script)) {
      CallHandler(*script, handler, owner);
    }
  }
}

// Uses the browser's own way to delay the first drawing of a page: a script
// that blocks rendering (<script blocking="render">). This one is never part of
// the page. Unlike hiding the page with CSS, it lets the program focus and
// measure elements meanwhile.
void Page::HidePage() {
  blink::Document* document = window_ ? window_->document() : nullptr;
  // Null for documents that aren't HTML, which are drawn at once.
  if (!document || !document->GetRenderBlockingResourceManager()) {
    return;
  }
  hiding_script_ = blink::MakeGarbageCollected<blink::HTMLScriptElement>(
      *document, blink::CreateElementFlags());
  document->GetRenderBlockingResourceManager()->AddPendingScript(
      *hiding_script_);
}

void Page::ShowPage() {
  if (!hiding_script_) {
    return;
  }
  blink::Persistent<blink::HTMLScriptElement> script =
      std::exchange(hiding_script_, nullptr);
  script->GetDocument().GetRenderBlockingResourceManager()->RemovePendingScript(
      *script);
}

std::string ReadScript(const Element& element) {
  blink::ScriptElementBase* script = ToScript(GetAs<blink::Element>(element));
  if (!script) {
    return {};
  }
  if (!script->HasSourceAttribute()) {
    return ToStd(script->ChildTextContent());
  }

  // Through Blink's loader rather than base::ReadFileToString(): it also works
  // in a sandboxed renderer process, and with data: URLs.
  blink::Document& document = script->GetDocument();
  blink::ExecutionContext* context = document.GetExecutionContext();
  blink::KURL url = document.CompleteURL(script->SourceAttributeValue());
  if (context) {
    blink::ResourceRequest request(url);
    request.SetRequestContext(blink::mojom::blink::RequestContextType::SCRIPT);
    request.SetRequestDestination(
        network::mojom::RequestDestination::kScript);
    blink::FetchParameters params(
        std::move(request),
        blink::ResourceLoaderOptions(context->GetCurrentWorld()));
    blink::Resource* resource =
        blink::RawResource::FetchSynchronously(params, document.Fetcher());
    if (resource && !resource->ErrorOccurred()) {
      std::string source;
      if (scoped_refptr<const blink::SharedBuffer> data =
              resource->ResourceBuffer()) {
        source.reserve(data->size());
        for (const auto& part : *data) {
          source.append(part.begin(), part.end());
        }
      }
      // Windows editors may start a UTF-8 file with this mark.
      constexpr std::string_view kMark = "\xEF\xBB\xBF";
      if (source.starts_with(kMark)) {
        source.erase(0, kMark.size());
      }
      return source;
    }
  }
  LOG(ERROR) << "kenochrome: can't read the script " << ToStd(url.GetString());
  return {};
}

}  // namespace internal

Document ScriptContext::document() const {
  return element_.ownerDocument();
}

std::string ScriptContext::source() const {
  return internal::ReadScript(element_);
}

void scripts::handle(std::string_view match, ScriptHandler handler) {
  std::string key = base::ToLowerASCII(match);
  if (handler) {
    internal::AllHandlers()[key] =
        std::make_shared<ScriptHandler>(std::move(handler));
  } else {
    internal::AllHandlers().erase(key);
  }
}

}  // namespace keno
