// Copyright 2026 George Raftopoulos
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "kenochrome/browser/keno_browser_main_parts.h"

#include "base/command_line.h"
// Exported by content, but the target that lists it is visible only to content.
#include "content/public/common/content_switches.h"  // nogncheck
#include "content/shell/browser/shell.h"
#include "content/shell/browser/shell_platform_delegate.h"

namespace kenochrome {

KenoBrowserMainParts::KenoBrowserMainParts() = default;
KenoBrowserMainParts::~KenoBrowserMainParts() = default;

// content_shell always opens a DevTools port, through which any program on the
// computer could control the page. Without --remote-debugging-port or
// --remote-debugging-pipe, do the same steps as content_shell except that one
// and its pages for listing folders.
int KenoBrowserMainParts::PreMainMessageLoopRun() {
  const base::CommandLine& command_line =
      *base::CommandLine::ForCurrentProcess();
  if (command_line.HasSwitch(switches::kRemoteDebuggingPort) ||
      command_line.HasSwitch(switches::kRemoteDebuggingPipe)) {
    return content::ShellBrowserMainParts::PreMainMessageLoopRun();
  }
  InitializeBrowserContexts();
  content::Shell::Initialize(CreateShellPlatformDelegate());
  InitializeMessageLoopContext();
  return 0;
}

}  // namespace kenochrome
