// Copyright 2026 George Raftopoulos
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef KENOCHROME_BROWSER_KENO_CONTENT_BROWSER_CLIENT_H_
#define KENOCHROME_BROWSER_KENO_CONTENT_BROWSER_CLIENT_H_

#include "content/shell/browser/shell_content_browser_client.h"

namespace kenochrome {

// LaunchOptions::hideUntilReady is false. The page's process needs to know.
inline constexpr char kShowEarly[] = "keno-show-early";

// The browser-process side of kenochrome: decides how pages are allowed to
// behave. Builds on content_shell's client for now.
class KenoContentBrowserClient : public content::ShellContentBrowserClient {
 public:
  KenoContentBrowserClient();
  KenoContentBrowserClient(const KenoContentBrowserClient&) = delete;
  KenoContentBrowserClient& operator=(const KenoContentBrowserClient&) = delete;
  ~KenoContentBrowserClient() override;

  // content::ContentBrowserClient:
  std::unique_ptr<content::BrowserMainParts> CreateBrowserMainParts(
      bool is_integration_test) override;
  void AppendExtraCommandLineSwitches(base::CommandLine* command_line,
                                      int child_process_id) override;
  void OverrideWebPreferences(content::WebContents* web_contents,
                              content::SiteInstance& main_frame_site,
                              blink::web_pref::WebPreferences* prefs) override;
  void WillCreateURLLoaderFactory(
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
      bool is_for_network_service) override;
};

}  // namespace kenochrome

#endif  // KENOCHROME_BROWSER_KENO_CONTENT_BROWSER_CLIENT_H_
