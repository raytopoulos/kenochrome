#include "KenoApi.h"
using namespace keno;

// Copyright 2026 George Raftopoulos
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

// Test for test/dom.html: checks the tree, class, dataset and event parts of
// kenochrome's C++ API, lists the results on the page, and puts "N/M passed"
// in the title so it can also be read through DevTools. Then it makes the
// page's item list interactive.

#include <any>
#include <string>
#include <vector>

#include "kenochrome/test/test_pages.h"

namespace {

struct Results {
  Element list;
  int passed = 0;
  int total = 0;

  void check(bool ok, const std::string& what) {
    ++total;
    passed += ok;
    Document document = list.ownerDocument();
    Element item = document.createElement("li");
    item.classList().add(ok ? "pass" : "fail");
    item.setTextContent(what);
    list.append(item);
  }
};

void CheckTree(Document document, Results& r) {
  r.check(document.documentElement().tagName() == "HTML",
          "documentElement is <html>");
  r.check(document.head() && document.body(), "head and body exist");

  Element outer = document.getElementById("outer");
  std::vector<Element> items = outer.querySelectorAll(".item");
  r.check(items.size() == 3, "querySelectorAll finds 3 items");
  r.check(outer.children().size() == 3 && outer.childElementCount() == 3,
          "children and childElementCount");
  r.check(outer.childNodes().size() > 3, "childNodes includes text nodes");
  r.check(outer.firstElementChild() == items[0] &&
              outer.lastElementChild() == items[2],
          "firstElementChild and lastElementChild");
  r.check(items[0].nextElementSibling() == items[1] &&
              items[1].previousElementSibling() == items[0],
          "element siblings");
  r.check(items[1].closest("section") == outer, "closest");
  r.check(items[2].matches(".item.last") && !items[2].matches(".first"),
          "matches");
  r.check(outer.querySelectorAll("((").empty() && !outer.querySelector("(("),
          "invalid selector gives an empty result");
  r.check(outer.contains(items[1]) && !items[1].contains(outer), "contains");
  r.check(items[0].parentElement() == outer && items[0].parentNode() == outer,
          "parentElement and parentNode");
}

void CheckChanges(Document document, Results& r) {
  Element outer = document.getElementById("outer");
  Element box = document.createElement("div");
  box.setId("box");
  r.check(box.id() == "box", "setId");

  // append() takes elements and strings together.
  Element b = document.createElement("b");
  b.setTextContent("bold");
  box.append("start ", b, " end");
  r.check(box.textContent() == "start bold end", "append(text, element, text)");
  r.check(box.innerHTML() == "start <b>bold</b> end", "innerHTML");
  box.prepend("[");
  box.append("]");
  r.check(box.textContent() == "[start bold end]", "prepend");

  outer.append(box);
  r.check(box.isConnected() && document.getElementById("box") == box,
          "appended element is in the document");

  Element before = document.createElement("i");
  Element after = document.createElement("u");
  box.before(before);
  box.after(after);
  r.check(box.previousElementSibling() == before &&
              box.nextElementSibling() == after,
          "before and after");
  Element replacement = document.createElement("span");
  after.replaceWith(replacement);
  r.check(!after.isConnected() && box.nextElementSibling() == replacement,
          "replaceWith");
  before.remove();
  replacement.remove();
  r.check(!before.parentNode(), "remove");

  Node clone = box.cloneNode(true);
  r.check(clone && clone.textContent() == box.textContent() &&
              !clone.isConnected(),
          "cloneNode(deep)");
  Node shallow = box.cloneNode();
  r.check(shallow && !shallow.hasChildNodes(), "cloneNode() is shallow");

  Element first = document.createElement("p");
  box.insertBefore(first, box.firstChild());
  r.check(box.firstChild() == first, "insertBefore");
  Element second = document.createElement("p");
  box.replaceChild(second, first);
  r.check(box.firstChild() == second && !first.parentNode(), "replaceChild");
  box.removeChild(second);
  r.check(box.firstChild() && box.firstChild() != second, "removeChild");
  r.check(!box.appendChild(box), "appending a node to itself is refused");

  r.check(box.setInnerHTML("<em>x</em><em>y</em>") &&
              box.querySelectorAll("em").size() == 2,
          "setInnerHTML");
  r.check(box.outerHTML() == "<div id=\"box\"><em>x</em><em>y</em></div>",
          "outerHTML");
  box.replaceChildren("only text");
  r.check(box.textContent() == "only text" && box.childElementCount() == 0,
          "replaceChildren");
  box.remove();

  Text text = document.createTextNode("héllo");
  r.check(text.nodeType() == Node::TEXT_NODE && text.data() == "héllo" &&
              text.length() == 5,
          "createTextNode, nodeType, data, length");
  text.setData("hi");
  r.check(text.data() == "hi", "setData");
  r.check(document.nodeType() == Node::DOCUMENT_NODE &&
              box.nodeType() == Node::ELEMENT_NODE,
          "nodeType of document and element");

  DocumentFragment fragment = document.createDocumentFragment();
  Element inFragment = document.createElement("div");
  inFragment.setId("in-fragment");
  fragment.append(inFragment, "text");
  r.check(fragment.getElementById("in-fragment") == inFragment,
          "DocumentFragment.getElementById");
  box.append(fragment);
  r.check(!fragment.hasChildNodes() && inFragment.parentNode() == box,
          "appending a fragment moves its children");
}

void CheckClassesAndData(Document document, Results& r) {
  Element el = document.createElement("div");
  DOMTokenList classes = el.classList();
  classes.add("a", "b", "c");
  r.check(classes.length() == 3 && classes.contains("b") &&
              el.className() == "a b c",
          "classList.add with several tokens");
  classes.remove("b");
  r.check(!classes.contains("b") && classes.item(1) == "c",
          "classList.remove and item");
  r.check(classes.toggle("d") && classes.contains("d") && !classes.toggle("d"),
          "classList.toggle");
  r.check(classes.toggle("e", true) && classes.toggle("e", true) &&
              !classes.toggle("e", false),
          "classList.toggle with force");
  r.check(classes.replace("a", "z") && classes.value() == "z c" &&
              !classes.replace("missing", "y"),
          "classList.replace and value");
  r.check(!classes.add("has space") && !classes.add(""),
          "invalid tokens are refused");
  el.setClassName("x y");
  r.check(classes.length() == 2 && classes.contains("x"), "setClassName");

  Element first = document.querySelector("#outer .first");
  DOMStringMap data = first.dataset();
  r.check(data.has("userId") && data.get("userId") == "7",
          "dataset reads data-user-id as userId");
  data.set("lastSeen", "today");
  r.check(first.getAttribute("data-last-seen") == "today",
          "dataset.set writes data-last-seen");
  r.check(data.keys() == std::vector<std::string>{"userId", "lastSeen"},
          "dataset keys");
  data.remove("lastSeen");
  r.check(!first.hasAttribute("data-last-seen"), "dataset.remove");

  r.check(el.toggleAttribute("hidden") && el.hasAttribute("hidden") &&
              !el.toggleAttribute("hidden"),
          "toggleAttribute");
  el.setAttribute("title", "t");
  r.check(el.getAttributeNames() == std::vector<std::string>{"class", "title"},
          "getAttributeNames");
}

void CheckEvents(Document document, Results& r) {
  Element outer = document.getElementById("outer");
  Element inner = outer.querySelector(".item");

  // These listeners capture local variables by reference. That is only safe
  // because nothing fires these made-up events after this function returns.

  // A CustomEvent carries any C++ value and bubbles to the parent.
  int seen_detail = 0;
  int parent_calls = 0;
  bool trusted = true;
  inner.addEventListener("ping", [&](Event& event) {
    std::any detail = event.as<CustomEvent>().detail();
    if (const int* value = std::any_cast<int>(&detail)) {
      seen_detail = *value;
    }
    trusted = event.isTrusted();
  });
  outer.addEventListener("ping", [&](Event& event) {
    ++parent_calls;
    r.check(event.eventPhase() == 3 && event.target() == inner &&
                event.currentTarget() == outer,
            "eventPhase, target and currentTarget while bubbling");
  });
  inner.dispatchEvent(CustomEvent("ping", {.bubbles = true, .detail = 42}));
  r.check(seen_detail == 42, "CustomEvent detail reaches the listener");
  r.check(!trusted, "events fired by the program are not trusted");
  r.check(parent_calls == 1, "bubbling event reaches the parent");
  r.check(!Event("x").as<MouseEvent>() && !Event("x").as<CustomEvent>(),
          "Event.as<T>() is empty for the wrong type");

  // once, removeEventListener, stopImmediatePropagation, preventDefault.
  int once_calls = 0;
  inner.addEventListener("tick", [&](Event&) { ++once_calls; },
                         {.once = true});
  int removable_calls = 0;
  EventListener removable =
      inner.addEventListener("tick", [&](Event&) { ++removable_calls; });
  inner.dispatchEvent(Event("tick"));
  inner.removeEventListener("tick", removable);
  inner.dispatchEvent(Event("tick"));
  r.check(once_calls == 1, "once listener runs once");
  r.check(removable_calls == 1, "removeEventListener");

  // A mutable lambda keeps its own state from one event to the next.
  int last_count = 0;
  inner.addEventListener("count", [&last_count, count = 0](Event&) mutable {
    last_count = ++count;
  });
  inner.dispatchEvent(Event("count"));
  inner.dispatchEvent(Event("count"));
  r.check(last_count == 2, "a mutable listener keeps its state");

  int later_calls = 0;
  inner.addEventListener("stop", [](Event& event) {
    event.stopImmediatePropagation();
  });
  inner.addEventListener("stop", [&](Event&) { ++later_calls; });
  inner.dispatchEvent(Event("stop"));
  r.check(later_calls == 0, "stopImmediatePropagation");

  inner.addEventListener("cancel", [](Event& event) {
    event.preventDefault();
  });
  Event cancelable("cancel", {.cancelable = true});
  r.check(!inner.dispatchEvent(cancelable) && cancelable.defaultPrevented(),
          "preventDefault makes dispatchEvent return false");
  r.check(!inner.dispatchEvent(Event()), "an empty event is not dispatched");
}

void MakeInteractive(Document document) {
  Element add = document.getElementById("add");
  Element items = document.getElementById("items");
  Element status = document.getElementById("status");

  // Handles may be captured: kenochrome releases listeners with the page.
  add.addEventListener("click", [items, status, count = 0](Event& event) mutable {
    MouseEvent mouse = event.as<MouseEvent>();
    Document doc = items.ownerDocument();
    Element item = doc.createElement("li");
    item.setTextContent("Item " + std::to_string(++count));
    item.dataset().set("index", std::to_string(count));
    if (mouse.shiftKey()) {
      items.prepend(item);
    } else {
      items.append(item);
    }
    status.setTextContent("click at " + std::to_string(int(mouse.clientX())) +
                          ", " + std::to_string(int(mouse.clientY())) +
                          ", button " + std::to_string(mouse.button()) +
                          (mouse.shiftKey() ? ", shift" : ""));
  });

  // One listener on the list handles clicks on every item (delegation).
  items.addEventListener("click", [status](Event& event) {
    Element item = event.target().as<Element>().closest("li");
    if (!item) {
      return;
    }
    bool done = item.classList().toggle("done");
    status.setTextContent(item.textContent() + (done ? " done" : " not done"));
  });

  document.addEventListener("keydown", [items, status](Event& event) {
    KeyboardEvent key = event.as<KeyboardEvent>();
    status.setTextContent("key \"" + key.key() + "\", code " + key.code());
    if (key.key() == "c") {
      for (Element done : items.querySelectorAll("li.done")) {
        done.remove();
      }
    }
  });
}

}  // namespace

void RunDomTest(Document document) {
  if (!document.getElementById("sandbox")) {
    return;  // Another page: nothing to do.
  }
  Results results{document.getElementById("results")};
  CheckTree(document, results);
  CheckChanges(document, results);
  CheckClassesAndData(document, results);
  CheckEvents(document, results);
  document.setTitle("dom test: " + std::to_string(results.passed) + "/" +
                    std::to_string(results.total) + " passed");
  MakeInteractive(document);
}
