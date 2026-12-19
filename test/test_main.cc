#include "KenoApi.h"
using namespace keno;

// Copyright 2026 George Raftopoulos
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

// The test program: kenoMain() hands the document to each test page's code,
// which recognizes its own page.

#include "kenochrome/test/test_pages.h"

void kenoMain(Document document) {
  RunButtonTest(document);
  RunDomTest(document);
  RunWindowTest(document);
  RunRichTest(document);
}
