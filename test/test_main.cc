#include "KenoApi.h"
using namespace keno;

// Copyright 2026 George Raftopoulos
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

// The test program. main() opens the page given on the command line:
//   kenochrome [--one-process] [--cpu] [--show-early] test/button.html
// The switches set the LaunchOptions. kenoMain() hands the document to each
// test page's code, which recognizes its own page.

#include <string_view>

#include "kenochrome/test/test_pages.h"

int main(int argc, char** argv) {
  LaunchOptions options;
  for (int i = 1; i < argc; ++i) {
    std::string_view argument = argv[i];
    if (argument == "--one-process") {
      options.singleProcess = true;
    } else if (argument == "--cpu") {
      options.gpu = false;
    } else if (argument == "--show-early") {
      options.hideUntilReady = false;
    }
  }
#if defined(__ANDROID__)
  // The app is started without a command line. This page links to the others.
  if (argc < 2 || std::string_view(argv[argc - 1]).starts_with("--")) {
    options.page = "test/index.html";
  }
#endif
  HandleTestScripts();
  return run(argc, argv, options);
}

void kenoMain(Document document) {
  RunButtonTest(document);
  RunDomTest(document);
  RunWindowTest(document);
  RunRichTest(document);
  RunScriptsTest(document);
}
