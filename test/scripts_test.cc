// Copyright 2026 George Raftopoulos
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

// Test of scripts::handle(), for test/scripts.html. The handler writes down
// what it is given and what the page looks like at that moment; kenoMain()
// checks it.

#include <algorithm>
#include <chrono>
#include <memory>
#include <string>
#include <thread>
#include <vector>

#include "kenochrome/test/results.h"
#include "kenochrome/test/test_pages.h"

using namespace keno;

namespace {

// Plain data, no handles, so it may be global. Never freed, because Chromium's
// build doesn't allow globals that need cleaning up at exit.
std::vector<std::string>& Ran() {
  static auto& ran = *new std::vector<std::string>;
  return ran;
}
std::string& FilePath() {
  static auto& path = *new std::string;
  return path;
}
bool g_above_existed = false;
bool g_below_existed = true;
bool g_focused = false;
double g_width = 0;
bool g_main_ran = false;
bool g_deferred_saw_below = false;
bool g_deferred_before_main = false;
bool g_drew_before_main = false;

// The program keeps running when the page is refreshed, and so do its globals:
// unlike in JavaScript, every page load has to start them afresh.
void Reset() {
  Ran().clear();
  FilePath().clear();
  g_above_existed = false;
  g_below_existed = true;
  g_focused = false;
  g_width = 0;
  g_main_ran = false;
  g_deferred_saw_below = false;
  g_deferred_before_main = false;
  g_drew_before_main = false;
}

void RunTestScript(const ScriptContext& script) {
  Document document = script.document();
  Element element = script.element();
  std::string source = script.source();
  if (source == "head") {
    Reset();  // The page's first script.
  }
  Ran().push_back(source);

  if (source == "head") {
    window().requestAnimationFrame(
        [](double) { g_drew_before_main = !g_main_ran; });
  } else if (source == "file") {
    FilePath() = script.path();
    Element above = document.getElementById("above");
    g_above_existed = !!above;
    g_below_existed = !!document.getElementById("below");
    // The page isn't shown yet, but can already be measured and focused.
    g_width = above.getBoundingClientRect().width();
    Element field = document.getElementById("field");
    field.focus();
    g_focused = document.activeElement() == field;
    Element inserted = document.createElement("p");
    inserted.setId("inserted");
    inserted.setTextContent("inserted by first.keno");
    element.after(inserted);
  } else if (source == "slow") {
    // After this the parser takes a break, in which the page could be drawn.
    std::this_thread::sleep_for(std::chrono::milliseconds(300));
  } else if (source == "deferred") {
    g_deferred_saw_below = !!document.getElementById("below");
    g_deferred_before_main = !g_main_ran;
  } else if (source == "moves itself") {
    document.body().prepend(element);
  }
}

size_t Count(const std::string& source) {
  return std::count(Ran().begin(), Ran().end(), source);
}

}  // namespace

void HandleTestScripts() {
  scripts::handle(".keno", RunTestScript);
  scripts::handle("text/keno", RunTestScript);
}

void RunScriptsTest(Document document) {
  Element target = document.getElementById("target");
  if (!target || !document.getElementById("file")) {
    return;  // Another page: nothing to do.
  }
  g_main_ran = true;
  auto results = std::make_shared<Results>(document, "scripts test");

  results->check(Ran() == std::vector<std::string>{"head", "file", "slow", "slow", "slow",
                                                   "upper case",
                                                   "moves itself", "grüße",
                                                   "from data", "", "svg",
                                                   "deferred"},
                 "scripts run once, in order, with their text");
  results->check(g_above_existed && !g_below_existed,
                 "a script runs while the page is parsed");
  Element inserted = document.getElementById("inserted");
  results->check(
      inserted && inserted.previousElementSibling().id() == "file" &&
          inserted.nextElementSibling().id() == "below",
      "a script can insert elements at its place");
  results->check(g_width == 123, "a script can measure the page");
  results->check(g_focused, "a script can focus an element");
  results->check(FilePath().ends_with("first.keno") &&
                     FilePath().find("scripts") != std::string::npos &&
                     FilePath().find("file:") == std::string::npos,
                 "path() is a file path");
  results->check(g_deferred_saw_below && g_deferred_before_main,
                 "a defer script runs after parsing, before kenoMain()");

  Element added = document.createElement("script");
  added.setAttribute("type", "text/keno");
  added.setTextContent("added");
  results->check(Count("added") == 0, "a new script waits to be added");
  target.append(added);
  results->check(Count("added") == 1, "a script added later runs at once");
  target.append(added);
  results->check(Count("added") == 1, "adding it again doesn't run it again");

  target.setInnerHTML("<script type='text/keno'>innerHTML</script>");
  results->check(Count("innerHTML") == 0,
                 "scripts in setInnerHTML() don't run");
  target.append(document.getElementById("template")
                    .as<HTMLTemplateElement>()
                    .content()
                    .cloneNode(true));
  results->check(Count("template") == 1, "scripts copied from a template run");

  scripts::handle("text/late", [](const ScriptContext& script) {
    Ran().push_back("late " + script.source());
  });
  Element late = document.createElement("script");
  late.setAttribute("type", "text/late");
  late.setTextContent("ok");
  target.append(late);
  results->check(Count("late ok") == 1, "kenoMain() can add a handler");
  scripts::handle("text/late", nullptr);

  // Two frames later the page has been drawn, and the iframe had its chance.
  const std::string drawn = "the page isn't drawn before kenoMain()";
  const std::string never = "other scripts and iframes' scripts don't run";
  results->expect(drawn);
  results->expect(never);
  window().setTimeout(
      [results, drawn, never] {
        results->arrive(drawn, !g_drew_before_main);
        results->arrive(never, std::none_of(Ran().begin(), Ran().end(),
                                            [](const std::string& source) {
                                              return source.find("never") !=
                                                     std::string::npos;
                                            }));
      },
      500);
}
