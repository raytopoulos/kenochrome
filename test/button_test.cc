#include "KenoApi.h"
using namespace keno;

// Copyright 2026 George Raftopoulos
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

// Test program for kenochrome's C++ API: colors the button on
// test/button.html and changes its color on every click. The page title
// shows the state, so the test can also be checked through DevTools.

#include <array>
#include <cstddef>
#include <string>

#include "kenochrome/test/test_pages.h"

namespace {

constexpr std::array<const char*, 4> kColors = {"tomato", "seagreen",
                                                "royalblue", "goldenrod"};

void ShowColor(Element button, size_t index) {
  std::string color = kColors[index % kColors.size()];
  button.style().setProperty("background-color", color);
  button.setTextContent("Color: " + color);
  button.ownerDocument().setTitle("button test: " + color);
}

}  // namespace

void RunButtonTest(Document document) {
  Element button = document.getElementById("colorButton");
  if (!button) {
    return;  // Another page: nothing to do.
  }

  ShowColor(button, 0);

  button.addEventListener("click", [button, clicks = size_t{0}](Event&) mutable {
    ShowColor(button, ++clicks);
  });
}
