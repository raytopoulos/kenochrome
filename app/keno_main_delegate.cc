// Copyright 2026 George Raftopoulos
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "kenochrome/app/keno_main_delegate.h"

#include "base/base_paths.h"
#include "base/command_line.h"
#include "base/files/file_path.h"
#include "base/path_service.h"
#include "build/build_config.h"
// Exported by content, but the target that lists it is visible only to content.
#include "content/public/common/content_switches.h"  // nogncheck
#include "kenochrome/browser/keno_content_browser_client.h"
#include "kenochrome/renderer/keno_content_renderer_client.h"
#include "net/base/filename_util.h"
#include "services/network/public/cpp/network_switches.h"
#include "url/gurl.h"

#if BUILDFLAG(IS_WIN)
#include "gpu/config/gpu_switches.h"
#include "ui/gl/gl_switches.h"
#endif

namespace kenochrome {

namespace {

// Chromium's main process. It passes the switches that child processes need on
// to them, so options are applied only here.
bool IsMainProcess() {
  return !base::CommandLine::ForCurrentProcess()->HasSwitch(
      switches::kProcessType);
}

#if !BUILDFLAG(IS_ANDROID)
// Replaces the command line's arguments (not its switches) with |url|, which
// is where content_shell looks for the page to open.
void SetStartupURL(const GURL& url) {
  base::CommandLine* command_line = base::CommandLine::ForCurrentProcess();
  base::CommandLine updated(command_line->GetProgram());
  for (const auto& [name, value] : command_line->GetSwitches()) {
    updated.AppendSwitchNative(name, value);
  }
  updated.AppendArg(url.spec());
  *command_line = updated;
}
#endif

}  // namespace

KenoMainDelegate::KenoMainDelegate(const keno::LaunchOptions& options)
    : options_(options) {}

KenoMainDelegate::~KenoMainDelegate() = default;

// The program's options become Chromium switches. Switches given on the command
// line keep working next to them.
std::optional<int> KenoMainDelegate::BasicStartupComplete() {
  if (IsMainProcess()) {
    base::CommandLine* command_line = base::CommandLine::ForCurrentProcess();
    if (options_.singleProcess) {
      command_line->AppendSwitch(switches::kSingleProcess);
    }
#if !BUILDFLAG(IS_ANDROID)
    // Chromium can't draw on the CPU on Android, and crashes with this switch.
    if (!options_.gpu) {
      command_line->AppendSwitch(switches::kDisableGpu);
    }
#endif
    if (!options_.hideUntilReady) {
      command_line->AppendSwitch(kShowEarly);
    }

#if BUILDFLAG(IS_WIN)
    // Chromium starts DirectComposition only in a separate GPU process, but
    // creates its windows for DirectComposition regardless, so with the GPU in
    // this process nothing would show. This switch turns off both halves.
    // tools/check_window.py checks that windows do show the page.
    if ((command_line->HasSwitch(switches::kSingleProcess) ||
         command_line->HasSwitch(switches::kInProcessGPU)) &&
        !command_line->HasSwitch(switches::kDisableGpu)) {
      command_line->AppendSwitch(switches::kDisableDirectComposition);
      // Without DirectComposition, Graphite (Skia's newer GPU backend) draws to
      // the window in a way that sometimes fails when the window is resized
      // while the page changes: "ResizeBuffers failed", and the GPU context has
      // to be created again. Skia's older backend, Ganesh, doesn't have this
      // problem. --enable-skia-graphite still turns Graphite on.
      if (!command_line->HasSwitch(switches::kEnableSkiaGraphite)) {
        command_line->AppendSwitch(switches::kDisableSkiaGraphite);
      }
    }
#endif

    // Pages never use the network: every host name and address is "not found".
    // KenoContentBrowserClient already refuses requests; this also stops what
    // isn't a request, such as <link rel="preconnect">.
    command_line->AppendSwitchASCII(network::switches::kHostResolverRules,
                                    "MAP * ^NOTFOUND");
  }
  return content::ShellMainDelegate::BasicStartupComplete();
}

// Runs after Chromium has registered its URL schemes; URLs can't be used
// before that.
void KenoMainDelegate::PreSandboxStartup() {
  content::ShellMainDelegate::PreSandboxStartup();
  // On Android, android/java/.../KenoActivity.java opens the page.
#if !BUILDFLAG(IS_ANDROID)
  if (!IsMainProcess()) {
    return;
  }
  if (!options_.page.empty()) {
    base::FilePath page = base::FilePath::FromUTF8Unsafe(options_.page);
    if (!page.IsAbsolute()) {
      page = base::PathService::CheckedGet(base::DIR_EXE).Append(page);
    }
    SetStartupURL(net::FilePathToFileURL(page));
  } else if (base::CommandLine::ForCurrentProcess()->GetArgs().empty()) {
    SetStartupURL(GURL("about:blank"));
  }
#endif
}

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
  renderer_client_ = 
      std::make_unique<KenoContentRendererClient>(/*hide_until_ready=*/
          !base::CommandLine::ForCurrentProcess()->HasSwitch(kShowEarly));
  return renderer_client_.get();
}

}  // namespace kenochrome
