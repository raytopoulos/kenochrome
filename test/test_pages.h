// Copyright 2026 George Raftopoulos
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

// The test pages' programs. Each does nothing on pages that aren't its own.

#ifndef KENOCHROME_TEST_TEST_PAGES_H_
#define KENOCHROME_TEST_TEST_PAGES_H_

#include "KenoApi.h"

void RunButtonTest(keno::Document document);  // test/button.html
void RunDomTest(keno::Document document);     // test/dom.html
void RunWindowTest(keno::Document document);  // test/window.html
void RunRichTest(keno::Document document);    // test/rich.html
void RunScriptsTest(keno::Document document);  // test/scripts.html

// Called before run(): the handlers for test/scripts.html.
void HandleTestScripts();

#endif  // KENOCHROME_TEST_TEST_PAGES_H_
