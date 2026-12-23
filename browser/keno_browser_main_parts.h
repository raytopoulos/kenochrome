// Copyright 2026 George Raftopoulos
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef KENOCHROME_BROWSER_KENO_BROWSER_MAIN_PARTS_H_
#define KENOCHROME_BROWSER_KENO_BROWSER_MAIN_PARTS_H_

#include "content/shell/browser/shell_browser_main_parts.h"

namespace kenochrome {

// content_shell's startup, except that DevTools is off unless the command line
// asks for it.
class KenoBrowserMainParts : public content::ShellBrowserMainParts {
 public:
  KenoBrowserMainParts();
  KenoBrowserMainParts(const KenoBrowserMainParts&) = delete;
  KenoBrowserMainParts& operator=(const KenoBrowserMainParts&) = delete;
  ~KenoBrowserMainParts() override;

  // content::BrowserMainParts:
  int PreMainMessageLoopRun() override;
};

}  // namespace kenochrome

#endif  // KENOCHROME_BROWSER_KENO_BROWSER_MAIN_PARTS_H_
