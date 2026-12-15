// Copyright 2026 George Raftopoulos
// Portions copyright 2012 The Chromium Authors
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

// Entry point of kenochrome. The same executable also runs Chromium's child
// processes (renderer, GPU, network...); ContentMain() decides which.

#include "build/build_config.h"
#include "content/public/app/content_main.h"
#include "kenochrome/app/keno_main_delegate.h"

#if BUILDFLAG(IS_WIN)
#include "base/command_line.h"
#include "base/win/dark_mode_support.h"
#include "base/win/win_util.h"
#include "content/public/app/sandbox_helper_win.h"
#include "sandbox/win/src/sandbox_types.h"

int APIENTRY wWinMain(HINSTANCE instance, HINSTANCE, wchar_t*, int) {
  // Load user32.dll and uxtheme.dll up front: the main thread may not block
  // on loading them later.
  base::win::PinUser32();
  base::win::AllowDarkModeForApp(true);

  // Sandbox initialization needs the command line before ContentMain().
  base::CommandLine::Init(0, nullptr);
  sandbox::SandboxInterfaceInfo sandbox_info = {nullptr};
  content::InitializeSandboxInfo(&sandbox_info);

  kenochrome::KenoMainDelegate delegate;
  content::ContentMainParams params(&delegate);
  params.instance = instance;
  params.sandbox_info = &sandbox_info;
  return content::ContentMain(std::move(params));
}

#else

int main(int argc, const char** argv) {
  kenochrome::KenoMainDelegate delegate;
  content::ContentMainParams params(&delegate);
  params.argc = argc;
  params.argv = argv;
  return content::ContentMain(std::move(params));
}

#endif  // BUILDFLAG(IS_WIN)
