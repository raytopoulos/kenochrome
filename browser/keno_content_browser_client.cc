// Copyright 2026 George Raftopoulos
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "kenochrome/browser/keno_content_browser_client.h"

#include "third_party/blink/public/common/web_preferences/web_preferences.h"

namespace kenochrome {

KenoContentBrowserClient::KenoContentBrowserClient() = default;
KenoContentBrowserClient::~KenoContentBrowserClient() = default;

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

}  // namespace kenochrome
