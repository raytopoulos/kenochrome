// Copyright 2026 George Raftopoulos
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "kenochrome/browser/keno_content_browser_client.h"

#include <tuple>
#include <utility>

#include "base/command_line.h"
#include "base/memory/self_deleting.h"
#include "kenochrome/browser/keno_blocked_url_loader_factory.h"
#include "kenochrome/browser/keno_browser_main_parts.h"
#include "services/network/public/cpp/url_loader_factory_builder.h"
#include "third_party/blink/public/common/web_preferences/web_preferences.h"

namespace kenochrome {

KenoContentBrowserClient::KenoContentBrowserClient() = default;
KenoContentBrowserClient::~KenoContentBrowserClient() = default;

std::unique_ptr<content::BrowserMainParts>
KenoContentBrowserClient::CreateBrowserMainParts(bool is_integration_test) {
  auto main_parts = std::make_unique<KenoBrowserMainParts>();
  set_browser_main_parts(main_parts.get());
  return main_parts;
}

void KenoContentBrowserClient::AppendExtraCommandLineSwitches(
    base::CommandLine* command_line,
    int child_process_id) {
  content::ShellContentBrowserClient::AppendExtraCommandLineSwitches(
      command_line, child_process_id);
  if (base::CommandLine::ForCurrentProcess()->HasSwitch(kShowEarly)) {
    command_line->AppendSwitch(kShowEarly);
  }
}

void KenoContentBrowserClient::OverrideWebPreferences(
    content::WebContents* web_contents,
    content::SiteInstance& main_frame_site,
    blink::web_pref::WebPreferences* prefs) {
  content::ShellContentBrowserClient::OverrideWebPreferences(
      web_contents, main_frame_site, prefs);

  // Pages never run JavaScript. V8 is still linked in, because Blink needs
  // it, but no page script executes. Debug pages from a normal Chrome through
  // --remote-debugging-port and chrome://inspect.
  prefs->javascript_enabled = false;
}

// kenochrome draws local user interfaces and is not a web browser. A program
// that needs the network uses a library of its own, so every request that would
// go to the network (http, https...) fails. Files and data: URLs don't come
// through here with |is_for_network_service| set.
void KenoContentBrowserClient::WillCreateURLLoaderFactory(
    content::BrowserContext* browser_context,
    content::RenderFrameHost* frame,
    int render_process_id,
    URLLoaderFactoryType type,
    const url::Origin& request_initiator,
    const net::IsolationInfo& isolation_info,
    std::optional<int64_t> navigation_id,
    ukm::SourceIdObj ukm_source_id,
    network::URLLoaderFactoryBuilder& factory_builder,
    mojo::PendingRemote<network::mojom::TrustedURLLoaderHeaderClient>*
        header_client,
    bool* bypass_redirect_checks,
    bool* disable_secure_dns,
    network::mojom::URLLoaderFactoryOverridePtr* factory_override,
    scoped_refptr<base::SequencedTaskRunner> navigation_response_task_runner,
    bool is_for_network_service) {
  if (!is_for_network_service) {
    return;
  }
  // Nothing is ever passed on to |to_network|, the real network.
  auto [receiver, to_network] = factory_builder.Append();
  base::MakeSelfDeleting<KenoBlockedURLLoaderFactory>(std::move(receiver));
}

}  // namespace kenochrome
