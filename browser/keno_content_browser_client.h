// Copyright 2026 George Raftopoulos
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef KENOCHROME_BROWSER_KENO_CONTENT_BROWSER_CLIENT_H_
#define KENOCHROME_BROWSER_KENO_CONTENT_BROWSER_CLIENT_H_

#include "content/shell/browser/shell_content_browser_client.h"

namespace kenochrome {

// The browser-process side of kenochrome: decides how pages are allowed to
// behave. Builds on content_shell's client for now.
class KenoContentBrowserClient : public content::ShellContentBrowserClient {
 public:
  KenoContentBrowserClient();
  KenoContentBrowserClient(const KenoContentBrowserClient&) = delete;
  KenoContentBrowserClient& operator=(const KenoContentBrowserClient&) = delete;
  ~KenoContentBrowserClient() override;

  // content::ContentBrowserClient:
  void OverrideWebPreferences(content::WebContents* web_contents,
                              content::SiteInstance& main_frame_site,
                              blink::web_pref::WebPreferences* prefs) override;
};

}  // namespace kenochrome

#endif  // KENOCHROME_BROWSER_KENO_CONTENT_BROWSER_CLIENT_H_
