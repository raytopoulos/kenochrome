// Copyright 2026 George Raftopoulos
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef KENOCHROME_APP_KENO_MAIN_DELEGATE_H_
#define KENOCHROME_APP_KENO_MAIN_DELEGATE_H_

#include <memory>

#include "content/shell/app/shell_main_delegate.h"

namespace kenochrome {

class KenoContentBrowserClient;
class KenoContentRendererClient;

// For now kenochrome reuses content_shell's startup code and window, and
// plugs in its own browser client. Parts of content_shell get replaced by
// kenochrome code over time.
class KenoMainDelegate : public content::ShellMainDelegate {
 public:
  KenoMainDelegate();
  KenoMainDelegate(const KenoMainDelegate&) = delete;
  KenoMainDelegate& operator=(const KenoMainDelegate&) = delete;
  ~KenoMainDelegate() override;

  // content::ContentMainDelegate:
  bool ShouldCreateFeatureList(InvokedIn invoked_in) override;
  bool ShouldInitializeMojo(InvokedIn invoked_in) override;
  content::ContentBrowserClient* CreateContentBrowserClient() override;
  content::ContentRendererClient* CreateContentRendererClient() override;

 private:
  std::unique_ptr<KenoContentBrowserClient> browser_client_;
  std::unique_ptr<KenoContentRendererClient> renderer_client_;
};

}  // namespace kenochrome

#endif  // KENOCHROME_APP_KENO_MAIN_DELEGATE_H_
