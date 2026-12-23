// Copyright 2026 George Raftopoulos
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "kenochrome/renderer/keno_content_renderer_client.h"

#include "kenochrome/renderer/keno_frame_observer.h"

namespace kenochrome {

KenoContentRendererClient::KenoContentRendererClient(bool hide_until_ready)
    : content::ShellContentRendererClient(/*is_browsertest=*/false),
      hide_until_ready_(hide_until_ready) {}

KenoContentRendererClient::~KenoContentRendererClient() = default;

void KenoContentRendererClient::RenderFrameCreated(
    content::RenderFrame* render_frame) {
  content::ShellContentRendererClient::RenderFrameCreated(render_frame);
  // Deletes itself when the frame goes away.
  new KenoFrameObserver(render_frame);
}

// The document has its first element, and the parser is about to continue.
void KenoContentRendererClient::RunScriptsAtDocumentStart(
    content::RenderFrame* render_frame) {
  content::ShellContentRendererClient::RunScriptsAtDocumentStart(render_frame);
  if (KenoFrameObserver* observer = KenoFrameObserver::Get(render_frame)) {
    observer->BeginPage(hide_until_ready_);
  }
}

// The page has just been parsed (JavaScript's DOMContentLoaded). The observers'
// DidDispatchDOMContentLoadedEvent() comes at the same time, but Blink forbids
// scripts there, and parts of the DOM then refuse to change.
void KenoContentRendererClient::RunScriptsAtDocumentEnd(
    content::RenderFrame* render_frame) {
  content::ShellContentRendererClient::RunScriptsAtDocumentEnd(render_frame);
  if (KenoFrameObserver* observer = KenoFrameObserver::Get(render_frame)) {
    observer->RunProgram();
  }
}

}  // namespace kenochrome
