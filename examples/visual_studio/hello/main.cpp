#include "KenoApi.h"
using namespace keno;

// Copyright 2026 George Raftopoulos
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

// The smallest useful program: an HTML page with its backend in C++.

#include <string>

int main(int argc, char** argv) {
  return run(argc, argv, {.page = "ui/index.html"});
}

void kenoMain(Document document) {
  Element count = document.getElementById("count");
  Element button = document.getElementById("add");
  button.addEventListener("click", [count, clicks = 0](Event&) mutable {
    ++clicks;
    count.setTextContent(std::to_string(clicks));
  });
}
