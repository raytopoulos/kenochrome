// Copyright 2026 George Raftopoulos
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

// Shows the results of a test page's checks in its #results list.

#ifndef KENOCHROME_TEST_RESULTS_H_
#define KENOCHROME_TEST_RESULTS_H_

#include <string>
#include <vector>

#include "KenoApi.h"

// Shared by the functions that report results. They are all released with the
// page, and this with them.
class Results {
 public:
  // `name` starts the title: "window test: 54/54 passed".
  Results(keno::Document document, std::string name);
  ~Results();
  Results(const Results&) = delete;
  Results& operator=(const Results&) = delete;

  void check(bool ok, const std::string& what);

  // Announces a result that comes later.
  void expect(const std::string& what);

  // Reports one; repeated reports are ignored.
  void arrive(const std::string& what, bool ok);

  // Whatever hasn't arrived by now failed.
  void giveUp();

 private:
  void showTitle();

  keno::Document document_;
  keno::Element list_;
  std::string name_;
  std::vector<std::string> waiting_;
  int passed_ = 0;
  int total_ = 0;
};

#endif  // KENOCHROME_TEST_RESULTS_H_
