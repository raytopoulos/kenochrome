// Copyright 2026 George Raftopoulos
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "kenochrome/test/results.h"

#include <algorithm>
#include <utility>

Results::Results(keno::Document document, std::string name)
    : document_(document),
      list_(document.getElementById("results")),
      name_(std::move(name)) {}

Results::~Results() = default;

void Results::check(bool ok, const std::string& what) {
  ++total_;
  passed_ += ok;
  keno::Element item = document_.createElement("li");
  item.classList().add(ok ? "pass" : "fail");
  item.setTextContent(what);
  list_.append(item);
}

void Results::expect(const std::string& what) {
  waiting_.push_back(what);
}

void Results::arrive(const std::string& what, bool ok) {
  auto it = std::find(waiting_.begin(), waiting_.end(), what);
  if (it == waiting_.end()) {
    return;
  }
  // `what` may be the string that erase() destroys.
  std::string text = what;
  waiting_.erase(it);
  check(ok, text);
  if (waiting_.empty()) {
    showTitle();
  }
}

void Results::giveUp() {
  for (const std::string& what : std::vector<std::string>(waiting_)) {
    arrive(what, false);
  }
}

void Results::showTitle() {
  document_.setTitle(name_ + ": " + std::to_string(passed_) + "/" +
                     std::to_string(total_) + " passed");
}
