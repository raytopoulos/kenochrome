// Copyright 2026 George Raftopoulos
// Portions copyright 2012 The Chromium Authors
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

// keno::run(): starts the engine. Chromium's child processes (renderer, GPU,
// network...), if the program uses them, are the same executable started
// again, and also end up here; ContentMain() decides which one this is.

#include <utility>

#include "build/build_config.h"
#include "content/public/app/content_main.h"
#include "kenochrome/api/KenoApi.h"
#include "kenochrome/app/keno_main_delegate.h"

#if BUILDFLAG(IS_WIN)
#include <windows.h>

#include "base/command_line.h"
#include "base/win/dark_mode_support.h"
#include "base/win/win_util.h"
#include "content/public/app/sandbox_helper_win.h"
#include "sandbox/win/src/sandbox_types.h"
#endif

namespace keno {

int run(int argc, char** argv, const LaunchOptions& options) {
  kenochrome::KenoMainDelegate delegate(options);
  content::ContentMainParams params(&delegate);

#if BUILDFLAG(IS_WIN)
  // Load user32.dll and uxtheme.dll up front: the main thread may not block
  // on loading them later.
  base::win::PinUser32();
  base::win::AllowDarkModeForApp(true);

  // Sandbox initialization needs the command line before ContentMain().
  // Windows gives it as Unicode, so argc and argv aren't used.
  base::CommandLine::Init(0, nullptr);
  sandbox::SandboxInterfaceInfo sandbox_info = {nullptr};
  content::InitializeSandboxInfo(&sandbox_info);

  params.instance = ::GetModuleHandle(nullptr);
  params.sandbox_info = &sandbox_info;
#else
  params.argc = argc;
  params.argv = const_cast<const char**>(argv);
#endif

  return content::ContentMain(std::move(params));
}

}  // namespace keno
