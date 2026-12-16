// Copyright 2026 George Raftopoulos
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "kenochrome/app/keno_main_delegate.h"

#include "kenochrome/browser/keno_content_browser_client.h"
#include "kenochrome/renderer/keno_content_renderer_client.h"

namespace kenochrome {

KenoMainDelegate::KenoMainDelegate() = default;
KenoMainDelegate::~KenoMainDelegate() = default;

// In the browser process, content_shell sets up the feature list and Mojo
// itself, through its own private browser client. Let content do both in
// every process instead, so our browser client fully replaces content_shell's.
bool KenoMainDelegate::ShouldCreateFeatureList(InvokedIn invoked_in) {
  return true;
}

bool KenoMainDelegate::ShouldInitializeMojo(InvokedIn invoked_in) {
  return true;
}

content::ContentBrowserClient* KenoMainDelegate::CreateContentBrowserClient() {
  browser_client_ = std::make_unique<KenoContentBrowserClient>();
  return browser_client_.get();
}

content::ContentRendererClient*
KenoMainDelegate::CreateContentRendererClient() {
  renderer_client_ = std::make_unique<KenoContentRendererClient>();
  return renderer_client_.get();
}

}  // namespace kenochrome
