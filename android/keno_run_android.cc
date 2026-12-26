// Copyright 2026 George Raftopoulos
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

// keno::run() on Android, where Java starts the app and the engine, not main().
// When Java has loaded this library, it calls NativeInitializationHook(), which
// runs the program's main() on a thread of its own. run() hands the options
// over and never returns, because Android ends apps without telling them. So
// what main() created stays alive as long as the page.

#include <jni.h>

#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "base/android/jni_android.h"
#include "base/android/library_loader/library_loader_hooks.h"
#include "base/command_line.h"
#include "base/logging.h"
#include "base/no_destructor.h"
#include "base/synchronization/waitable_event.h"
#include "base/threading/platform_thread.h"
#include "content/public/app/content_jni_onload.h"
#include "content/public/app/content_main.h"
// Exported by content, but the target that lists it is visible only to content.
#include "content/public/common/content_switches.h"  // nogncheck
#include "kenochrome/api/KenoApi.h"
#include "kenochrome/app/keno_main_delegate.h"

// The program's main(). C++ doesn't allow calling main() by its name.
extern "C" int KenoProgramMain(int argc, char** argv) __asm__("main");

namespace {

// KenoActivity.java reads it.
constexpr char kPage[] = "keno-page";

struct Program {
  base::WaitableEvent ready;  // run() was called, or main() returned.
  std::unique_ptr<keno::LaunchOptions> options;
};

Program& GetProgram() {
  static base::NoDestructor<Program> program;
  return *program;
}

class ProgramThread : public base::PlatformThread::Delegate {
 public:
  explicit ProgramThread(std::vector<std::string> arguments)
      : arguments_(std::move(arguments)) {}

  void ThreadMain() override {
    base::PlatformThread::SetName("KenoMain");
    std::vector<char*> argv;
    for (std::string& argument : arguments_) {
      argv.push_back(argument.data());
    }
    argv.push_back(nullptr);
    int code = KenoProgramMain(static_cast<int>(arguments_.size()), argv.data());
    // run() doesn't return, so main() didn't call it.
    LOG(ERROR) << "kenochrome: main() returned " << code
               << " without calling keno::run().";
    GetProgram().ready.Signal();
  }

 private:
  std::vector<std::string> arguments_;
};

}  // namespace

namespace keno {

int run(int argc, char** argv, const LaunchOptions& options) {
  Program& program = GetProgram();
  CHECK(!program.options) << "keno::run() may only be called once.";
  program.options = std::make_unique<LaunchOptions>(options);
  program.ready.Signal();
  base::WaitableEvent never;
  never.Wait();
  return 0;
}

}  // namespace keno

// Runs in every process of the app: Chromium's child processes start the
// program again, as on other systems. Its name is Chromium's; a process without
// Java looks for this function directly.
bool NativeInitializationHook(
    base::android::LibraryProcessType library_process_type) {
  // Java's command line. Empty unless a developer sets one.
  std::vector<std::string> arguments;
  if (base::CommandLine::InitializedForCurrentProcess()) {
    arguments = base::CommandLine::ForCurrentProcess()->argv();
  }
  if (arguments.empty()) {
    arguments.emplace_back();
  }
  arguments[0] = "kenochrome";

  Program& program = GetProgram();
  // Neither the thread nor its delegate ever ends.
  if (!base::PlatformThread::CreateNonJoinable(
          0, new ProgramThread(std::move(arguments)))) {
    return false;
  }
  program.ready.Wait();
  if (!program.options) {
    return false;
  }

  // What KenoActivity.java needs to know before it starts the engine.
  if (library_process_type == base::android::PROCESS_BROWSER) {
    base::CommandLine* command_line = base::CommandLine::ForCurrentProcess();
    std::string page = program.options->page;
    if (page.empty() && !command_line->GetArgs().empty()) {
      page = command_line->GetArgs()[0];
    }
    command_line->AppendSwitchNative(kPage, page);
    if (program.options->singleProcess &&
        !command_line->HasSwitch(switches::kSingleProcess)) {
      command_line->AppendSwitch(switches::kSingleProcess);
    }
  }

  if (!content::android::OnJNIOnLoadInit()) {
    return false;
  }
  content::SetContentMainDelegate(
      new kenochrome::KenoMainDelegate(*program.options));
  return true;
}

// Called when Java loads this library.
JNI_EXPORT jint JNI_OnLoad(JavaVM* vm, void* reserved) {
  base::android::InitVM(vm);
  base::android::SetNativeInitializationHook(NativeInitializationHook);
  return JNI_VERSION_1_4;
}
