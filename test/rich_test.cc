#include "KenoApi.h"
using namespace keno;

// Copyright 2026 George Raftopoulos
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

// Test for test/rich.html: checks the component, style sheet, animation,
// dialog, popover, range and selection parts of kenochrome's C++ API. Like
// window_test.cc, the title says "N/M passed" once all results have arrived.

#include <cctype>
#include <memory>
#include <string>
#include <vector>

#include "kenochrome/test/results.h"
#include "kenochrome/test/test_pages.h"

namespace {

using SharedResults = std::shared_ptr<Results>;

std::string Computed(const Element& element, const char* property) {
  return getComputedStyle(element).getPropertyValue(property);
}

// Checks -------------------------------------------------------------------------

void CheckComponents(Document document, SharedResults r) {
  HTMLTemplateElement card =
      document.getElementById("card-template").as<HTMLTemplateElement>();
  r->check(card && card.content().querySelector("slot") &&
               !document.querySelector("#card-template slot"),
           "a template's content is apart from the document");

  Element host = document.getElementById("host");
  Element title = document.getElementById("host-title");
  ShadowRoot root = host.attachShadow({.delegatesFocus = true});
  r->check(root && root.host() == host && host.shadowRoot() == root &&
               root.mode() == "open" && root.delegatesFocus() &&
               root.slotAssignment() == "named",
           "attachShadow, shadowRoot, host, mode");
  r->check(!host.attachShadow() &&
               !document.createElement("input").attachShadow() &&
               !document.createElement("div").attachShadow({.mode = "ajar"}),
           "attachShadow refuses a second root, <input> and an unknown mode");
  root.append(card.content().cloneNode(true));
  r->check(root.querySelector("h3") && !document.querySelector("#host h3") &&
               card.content().querySelector("h3"),
           "a shadow tree made from a template, hidden from the document");
  r->check(Node(root).as<ShadowRoot>() == root &&
               !Node(host).as<ShadowRoot>(),
           "as<ShadowRoot>()");

  HTMLSlotElement slot =
      root.querySelector("slot[name=title]").as<HTMLSlotElement>();
  HTMLSlotElement rest =
      root.querySelector("slot:not([name])").as<HTMLSlotElement>();
  r->check(slot.name() == "title" && title.slot() == "title" &&
               title.assignedSlot() == slot &&
               slot.assignedElements() == std::vector<Element>{title} &&
               rest.assignedNodes().size() == 1 &&
               rest.assignedElements().empty(),
           "slots: assignedSlot, assignedElements, assignedNodes");
  r->expect("slotchange");
  slot.addEventListener("slotchange", [r, slot](Event&) {
    r->arrive("slotchange", slot.assignedNodes().empty() &&
                                slot.assignedNodes(true).size() == 1);
  });
  title.setSlot("elsewhere");

  Element closed_host = document.createElement("div");
  ShadowRoot closed = closed_host.attachShadow(
      {.mode = "closed", .slotAssignment = "manual"});
  bool html = closed.setInnerHTML("<slot></slot>");
  r->check(html && closed.mode() == "closed" && !closed_host.shadowRoot() &&
               closed.innerHTML() == "<slot></slot>",
           "a closed shadow root, innerHTML");
  Text text = document.createTextNode("text");
  closed_host.append(text);
  HTMLSlotElement manual = closed.firstChild().as<HTMLSlotElement>();
  bool before = manual.assignedNodes().empty();
  r->check(before && manual.assign({text}) &&
               manual.assignedNodes().size() == 1 &&
               !manual.assign({document}),
           "manual slot assignment");

  // A point inside the component: the document only sees the host.
  host.scrollIntoView();
  DOMRect rect = root.querySelector("h3").getBoundingClientRect();
  double x = rect.left() + 2;
  double y = rect.top() + rect.height() / 2;
  r->check(document.elementFromPoint(x, y) == host &&
               root.elementFromPoint(x, y) == slot,
           "elementFromPoint of a shadow root");
  window().scrollTo(0, 0);
}

void CheckStyleSheets(Document document, SharedResults r) {
  Element styled = document.getElementById("styled");
  CSSStyleSheet sheet("#styled { color: rgb(1, 2, 3) } p { margin: 1px }");
  r->check(!CSSStyleSheet() && sheet && sheet.cssRules().size() == 2 &&
               !sheet.ownerNode() && document.adoptedStyleSheets().empty(),
           "CSSStyleSheet from text");
  std::string before = Computed(styled, "color");
  r->check(document.setAdoptedStyleSheets({sheet}) &&
               document.adoptedStyleSheets() ==
                   std::vector<CSSStyleSheet>{sheet} &&
               before != "rgb(1, 2, 3)" &&
               Computed(styled, "color") == "rgb(1, 2, 3)",
           "setAdoptedStyleSheets applies a sheet");

  CSSStyleRule rule = sheet.cssRules()[0].as<CSSStyleRule>();
  r->check(rule.type() == CSSRule::STYLE_RULE &&
               rule.selectorText() == "#styled" &&
               rule.cssText() == "#styled { color: rgb(1, 2, 3); }" &&
               rule.parentStyleSheet() == sheet && !rule.parentRule(),
           "CSSStyleRule");
  rule.style().setProperty("color", "rgb(4, 5, 6)");
  bool changed = Computed(styled, "color") == "rgb(4, 5, 6)";
  rule.setSelectorText("#nothing");
  r->check(changed && Computed(styled, "color") == before,
           "changing a rule's style and selector");

  r->check(sheet.insertRule("@media all { #styled { color: rgb(7, 8, 9) } }") &&
               Computed(styled, "color") == "rgb(7, 8, 9)" &&
               sheet.cssRules()[0].type() == CSSRule::MEDIA_RULE &&
               sheet.cssRules()[0].cssRules().size() == 1 &&
               !sheet.cssRules()[0].as<CSSStyleRule>(),
           "insertRule, and a rule that contains others");
  r->check(!sheet.insertRule("not a rule") && !sheet.insertRule("a {}", 9) &&
               !sheet.deleteRule(9) && sheet.deleteRule(0) &&
               sheet.cssRules().size() == 2,
           "insertRule and deleteRule refuse bad input");

  bool replaced = sheet.replaceSync("div { color: rgb(9, 9, 9) }");
  bool on = Computed(styled, "color") == "rgb(9, 9, 9)";
  sheet.setDisabled(true);
  r->check(replaced && on && sheet.disabled() &&
               Computed(styled, "color") == before,
           "replaceSync and setDisabled");
  sheet.setDisabled(false);

  // A shadow root can use the same sheet; the page's styles stay out of it.
  ShadowRoot root = document.getElementById("host").shadowRoot();
  Element inside = document.createElement("div");
  root.append(inside);
  document.setAdoptedStyleSheets({});
  std::string outside = Computed(styled, "color");
  r->check(root.setAdoptedStyleSheets({sheet}) &&
               Computed(inside, "color") == "rgb(9, 9, 9)" &&
               outside == before,
           "a shadow root's sheet applies only inside it");
  root.setAdoptedStyleSheets({});
  inside.remove();

  std::vector<CSSStyleSheet> page = document.styleSheets();
  r->check(page.size() == 1 &&
               page[0].ownerNode() == document.querySelector("style") &&
               !page[0].replaceSync("") && !page[0].cssRules().empty() &&
               !document.setAdoptedStyleSheets({page[0]}) &&
               document.adoptedStyleSheets().empty(),
           "document.styleSheets; a <style> sheet can't be adopted");
}

void CheckAnimations(Document document, SharedResults r) {
  Element box = document.getElementById("animated");
  Animation fade = box.animate({{{"opacity", "0"}}, {{"opacity", "1"}}},
                               {.duration = 1000, .fill = "both", .id = "fade"});
  bool running = fade.playState() == "running";
  fade.pause();
  fade.setCurrentTime(500);
  r->check(running && fade.playState() == "paused" && fade.id() == "fade" &&
               fade.currentTime() == 500 && Computed(box, "opacity") == "0.5",
           "animate, pause, setCurrentTime");
  r->check(box.getAnimations() == std::vector<Animation>{fade} &&
               document.body().getAnimations().empty() &&
               !document.body().getAnimations(true).empty(),
           "getAnimations");
  r->check(fade.finish() && fade.playState() == "finished" &&
               Computed(box, "opacity") == "1" && fade.commitStyles() &&
               box.style().getPropertyValue("opacity") == "1",
           "finish and commitStyles");
  fade.cancel();
  r->check(fade.playState() == "idle" && !fade.currentTime(), "cancel");
  box.removeAttribute("style");

  // Offsets, custom easing, and both ways to write a name.
  Animation steps = box.animate(
      {Keyframe({{"background-color", "rgb(0, 0, 0)"}, {"marginLeft", "0px"}},
                {.easing = "steps(1, end)"}),
       Keyframe({{"backgroundColor", "rgb(100, 0, 0)"},
                 {"margin-left", "10px"}},
                {.offset = 0.2}),
       Keyframe({{"background-color", "rgb(200, 0, 0)"},
                 {"margin-left", "30px"}})},
      100);
  steps.pause();
  steps.setCurrentTime(10);
  bool held = Computed(box, "background-color") == "rgb(0, 0, 0)";
  steps.setCurrentTime(60);
  r->check(held && Computed(box, "background-color") == "rgb(150, 0, 0)" &&
               Computed(box, "margin-left") == "20px",
           "keyframe offset, easing and property names");
  steps.cancel();

  std::vector<Keyframe> two = {{{"opacity", "0"}}, {{"opacity", "1"}}};
  r->check(
      !box.animate(two, {.duration = -1}) &&
          !box.animate(two, {.duration = 1, .easing = "wobbly"}) &&
          !box.animate(two, {.duration = 1, .fill = "half"}) &&
          !box.animate({Keyframe({{"opacity", "0"}}, {.offset = 2})}, 1) &&
          box.getAnimations().empty(),
      "animate refuses invalid input");

  r->expect("Animation's finish event");
  Animation quick = box.animate(two, 50);
  quick.addEventListener("finish", [r, quick](Event& event) {
    r->arrive("Animation's finish event",
              event.target().as<Animation>() == quick &&
                  quick.playState() == "finished");
  });

  // Animations that come from CSS.
  r->expect("AnimationEvent");
  Element css = document.getElementById("css-animated");
  css.addEventListener("animationend", [r](Event& event) {
    AnimationEvent e = event.as<AnimationEvent>();
    r->arrive("AnimationEvent", e.animationName() == "appear" &&
                                    e.elapsedTime() == 0.05 &&
                                    e.pseudoElement().empty());
  });
  css.classList().add("go");

  r->expect("TransitionEvent");
  Element transition = document.getElementById("css-transition");
  transition.addEventListener("transitionend", [r](Event& event) {
    TransitionEvent e = event.as<TransitionEvent>();
    r->arrive("TransitionEvent",
              e.propertyName() == "width" && e.elapsedTime() == 0.05);
  });
  // Transitions only start once the page is shown, after kenoMain().
  window().requestAnimationFrame([transition](double) {
    // A transition needs a style to start from, so ask for it.
    Computed(transition, "width");
    transition.style().setProperty("width", "20px");
  });
}

void CheckDialogs(Document document, SharedResults r) {
  HTMLDialogElement dialog =
      document.getElementById("test-dialog").as<HTMLDialogElement>();
  r->expect("the dialog's close event");
  dialog.addEventListener("close", [r, dialog](Event&) {
    r->arrive("the dialog's close event", dialog.returnValue() == "done");
  });
  bool modal = dialog.showModal() && dialog.open() && dialog.matches(":modal");
  // JavaScript throws here: it is already open as a modal dialog.
  bool refused = !dialog.show();
  dialog.close("done");
  r->check(modal && refused && !dialog.open() &&
               dialog.returnValue() == "done",
           "dialog: showModal, close, returnValue");
  HTMLDialogElement loose =
      document.createElement("dialog").as<HTMLDialogElement>();
  r->check(!loose.showModal() && !loose.open(),
           "showModal refuses a dialog outside the document");
  loose.setClosedBy("any");
  r->check(loose.closedBy() == "any", "closedBy");

  Element popover = document.getElementById("test-popover");
  r->check(popover.popover().empty() && !popover.showPopover(),
           "showPopover refuses an element that isn't a popover");
  popover.setPopover("auto");
  std::string states;
  EventListener listener =
      popover.addEventListener("beforetoggle", [&states](Event& event) {
        ToggleEvent e = event.as<ToggleEvent>();
        states += e.oldState() + ">" + e.newState() + " ";
      });
  bool shown = popover.showPopover() && popover.matches(":popover-open");
  bool hidden = !popover.togglePopover() && !popover.matches(":popover-open");
  bool forced = popover.togglePopover(true) && popover.togglePopover(true);
  popover.hidePopover();
  popover.removeEventListener("beforetoggle", listener);
  r->check(popover.popover() == "auto" && shown && hidden && forced &&
               !popover.matches(":popover-open"),
           "showPopover, hidePopover, togglePopover");
  r->check(states == "closed>open open>closed closed>open open>closed ",
           "beforetoggle and ToggleEvent");

  r->expect("the popover's toggle event");
  Element second = document.getElementById("test-popover-2");
  second.addEventListener("toggle", [r, second](Event& event) {
    ToggleEvent e = event.as<ToggleEvent>();
    r->arrive("the popover's toggle event",
              e.oldState() == "closed" && e.newState() == "open");
    second.hidePopover();
  });
  second.showPopover();
}

void CheckRanges(Document document, SharedResults r) {
  Element para = document.getElementById("para");
  Node hello = para.firstChild();
  Node world = para.lastChild();
  Range range = document.createRange();
  r->check(range && range.collapsed() && range.startContainer() == document,
           "createRange");
  r->check(range.selectNodeContents(para) &&
               range.toString() == "Hello big world" &&
               range.startContainer() == para && range.endOffset() == 3 &&
               range.commonAncestorContainer() == para,
           "selectNodeContents, toString");
  Range part = range.cloneRange();
  r->check(part.setStart(hello, 4) && part.setEnd(world, 2) &&
               part.toString() == "o big w" && !part.setStart(hello, 99) &&
               !part.setStartBefore(Node()),
           "setStart, setEnd, cloneRange");
  r->check(range.compareBoundaryPoints(Range::START_TO_START, part) == -1 &&
               range.compareBoundaryPoints(Range::END_TO_END, part) == 1 &&
               !range.compareBoundaryPoints(9, part) &&
               part.comparePoint(hello, 0) == -1 &&
               part.isPointInRange(hello, 5) &&
               part.intersectsNode(world) &&
               !part.intersectsNode(document.head()),
           "comparing ranges and points");
  DOMRect rect = part.getBoundingClientRect();
  r->check(rect.width() > 0 && rect.width() < para.offsetWidth() &&
               part.getClientRects().size() >= 3,
           "a range's rectangles");

  DocumentFragment copy = part.cloneContents();
  r->check(copy.textContent() == "o big w" && copy.childElementCount() == 1 &&
               para.textContent() == "Hello big world",
           "cloneContents");
  // Edit a copy of the paragraph.
  Element work = para.cloneNode(true).as<Element>();
  Range edit = document.createRange();
  edit.selectNode(work.querySelector("b"));
  DocumentFragment moved = edit.extractContents();
  bool extracted = moved.textContent() == "big" &&
                   work.textContent() == "Hello  world" && edit.collapsed();
  bool inserted = edit.insertNode(
      edit.createContextualFragment("<i>small</i>"));
  edit.selectNodeContents(work.firstChild());
  bool wrapped = edit.surroundContents(document.createElement("u"));
  r->check(extracted && inserted && wrapped &&
               work.innerHTML() == "<u>Hello </u><i>small</i> world",
           "extractContents, insertNode, surroundContents");

  Selection selection = document.getSelection();
  r->check(selection && selection == window().getSelection() &&
               selection == getSelection(),
           "getSelection");
  r->expect("selectionchange");
  document.addEventListener("selectionchange", [r](Event&) {
    r->arrive("selectionchange", true);
  });
  r->check(selection.selectAllChildren(para) && selection.rangeCount() == 1 &&
               selection.type() == "Range" &&
               selection.toString() == "Hello big world" &&
               selection.containsNode(para.querySelector("b")) &&
               selection.getRangeAt(0).toString() == "Hello big world" &&
               !selection.getRangeAt(1),
           "selectAllChildren, rangeCount, getRangeAt");
  r->check(selection.setBaseAndExtent(world, 3, hello, 2) &&
               selection.anchorNode() == world &&
               selection.anchorOffset() == 3 &&
               selection.focusNode() == hello &&
               selection.focusOffset() == 2 &&
               selection.toString() == "llo big wo",
           "a backward selection");
  bool collapsed = selection.collapse(hello, 1) && selection.isCollapsed() &&
                   selection.type() == "Caret";
  selection.modify("extend", "forward", "character");
  r->check(collapsed && selection.toString() == "e" &&
               selection.extend(hello, 3) && selection.toString() == "el",
           "collapse, modify, extend");
  selection.removeAllRanges();
  bool none = selection.rangeCount() == 0 && selection.type() == "None";
  selection.addRange(part);
  r->check(none && selection.toString() == "o big w",
           "removeAllRanges, addRange");
  selection.removeAllRanges();
}

void CheckDataTransfer(SharedResults r) {
  DataTransfer data = DataTransfer::create();
  data.setData("text", "plain");
  data.setData("application/x-keno", "own");
  r->check(!DataTransfer() && data.getData("text/plain") == "plain" &&
               data.getData("application/x-keno") == "own" &&
               data.types().size() == 2 && data.files().empty(),
           "DataTransfer: setData, getData, types");
  data.clearData("text");
  bool one = data.types().size() == 1;
  data.clearData();
  r->check(one && data.types().empty(), "DataTransfer: clearData");
}

// Demos ----------------------------------------------------------------------------

constexpr char kLight[] =
    ":host { border: 1px solid gray; border-radius: 8px; padding: 1em;"
    "        width: 180px; }"
    "h3 { margin: 0; color: steelblue; }";
constexpr char kDark[] =
    ":host { border-radius: 8px; padding: 1em; width: 180px;"
    "        background: #223; color: #eee; }"
    "h3 { margin: 0; color: gold; }";

void StartCards(Document document) {
  HTMLTemplateElement card =
      document.getElementById("card-template").as<HTMLTemplateElement>();
  CSSStyleSheet theme(kLight);
  for (const Element& host : document.querySelectorAll(".card")) {
    ShadowRoot root = host.attachShadow();
    root.setAdoptedStyleSheets({theme});
    root.append(card.content().cloneNode(true));
  }
  document.getElementById("theme").addEventListener(
      "click", [theme, dark = false](Event&) mutable {
        dark = !dark;
        theme.replaceSync(dark ? kDark : kLight);
      });
}

void StartAnimation(Document document) {
  Element ball = document.getElementById("ball");
  Element state = document.getElementById("roll-state");
  auto roll = std::make_shared<Animation>();
  document.getElementById("bounce").addEventListener(
      "click", [ball, state, roll](Event&) {
        if (*roll) {
          roll->cancel();
        }
        *roll = ball.animate(
            {{{"transform", "none"}},
             {{"transform", "translateX(300px) scale(1.5)"}}},
            {.duration = 1000,
             .iterations = 4,
             .easing = "ease-in-out",
             .direction = "alternate"});
        state.setTextContent("rolling");
        roll->addEventListener(
            "finish", [state](Event&) { state.setTextContent("finished"); });
      });
  document.getElementById("pause").addEventListener(
      "click", [state, roll](Event&) {
        if (roll->playState() == "running") {
          roll->pause();
        } else if (roll->playState() == "paused") {
          roll->play();
        } else {
          return;
        }
        state.setTextContent(roll->playState());
      });
}

void StartDialogs(Document document) {
  HTMLDialogElement ask =
      document.getElementById("ask").as<HTMLDialogElement>();
  Element answer = document.getElementById("answer");
  document.getElementById("open-dialog").addEventListener(
      "click", [ask](Event&) {
        ask.setReturnValue("");
        ask.showModal();
      });
  ask.addEventListener("close", [ask, answer](Event&) {
    std::string value = ask.returnValue();
    answer.setTextContent("You said: " + (value.empty() ? "nothing" : value));
  });
  Element menu = document.getElementById("menu");
  Element open_menu = document.getElementById("open-menu");
  open_menu.addEventListener("click", [menu, open_menu](Event&) {
    menu.showPopover(open_menu);
  });
}

void StartDragging(Document document) {
  Element tasks = document.getElementById("tasks");
  auto dragged = std::make_shared<Element>();
  tasks.addEventListener("dragstart", [dragged](Event& event) {
    *dragged = event.target().as<Element>();
    DataTransfer data = event.as<DragEvent>().dataTransfer();
    data.setData("text/plain", dragged->textContent());
    data.setEffectAllowed("move");
    dragged->classList().add("dragged");
  });
  tasks.addEventListener("dragover", [dragged](Event& event) {
    Element over = event.target().as<Element>();
    if (!*dragged || !over) {
      return;  // something that isn't one of the rows
    }
    event.preventDefault();  // allow dropping here
    Element row = over.closest("li");
    if (!row || row == *dragged) {
      return;
    }
    DOMRect rect = row.getBoundingClientRect();
    bool after =
        event.as<DragEvent>().clientY() > rect.top() + rect.height() / 2;
    if (after) {
      row.after(*dragged);
    } else {
      row.before(*dragged);
    }
  });
  tasks.addEventListener("drop", [](Event& event) { event.preventDefault(); });
  tasks.addEventListener("dragend", [dragged](Event&) {
    if (*dragged) {
      dragged->classList().remove("dragged");
      *dragged = Element();
    }
  });

  Element files = document.getElementById("files");
  files.addEventListener("dragover", [files](Event& event) {
    event.preventDefault();
    event.as<DragEvent>().dataTransfer().setDropEffect("copy");
    files.classList().add("over");
  });
  files.addEventListener("dragleave", [files](Event&) {
    files.classList().remove("over");
  });
  files.addEventListener("drop", [files](Event& event) {
    event.preventDefault();
    files.classList().remove("over");
    std::string text;
    for (const File& file : event.as<DragEvent>().dataTransfer().files()) {
      text += file.path() + " (" + std::to_string(file.size()) + " bytes)\n";
    }
    files.setTextContent(text.empty() ? "That wasn't a file." : text);
  });
}

void StartClipboard(Document document) {
  HTMLInputElement clip =
      document.getElementById("clip").as<HTMLInputElement>();
  document.getElementById("copy").addEventListener("click", [clip](Event&) {
    navigator().clipboard().writeText(clip.value());
  });
  document.getElementById("paste").addEventListener("click", [clip](Event&) {
    clip.setValue(navigator().clipboard().readText());
  });
  document.getElementById("stamped").addEventListener(
      "copy", [](Event& event) {
        std::string text = getSelection().toString();
        for (char& c : text) {
          c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
        }
        event.as<ClipboardEvent>().clipboardData().setData("text/plain", text);
        event.preventDefault();
      });
}

void StartSelection(Document document) {
  Element selected = document.getElementById("selected");
  document.addEventListener("selectionchange", [selected](Event&) {
    selected.setTextContent(getSelection().toString());
  });
  document.getElementById("mark").addEventListener(
      "click", [document](Event&) {
        Selection selection = getSelection();
        if (selection.isCollapsed()) {
          return;
        }
        // Works if the selection doesn't cut through an element.
        selection.getRangeAt(0).surroundContents(
            document.createElement("mark"));
        selection.removeAllRanges();
      });
}

}  // namespace

void RunRichTest(Document document) {
  if (!document.getElementById("card-template")) {
    return;  // Another page: nothing to do.
  }
  auto results = std::make_shared<Results>(document, "rich test");
  document.setTitle("rich test: waiting");
  CheckComponents(document, results);
  CheckStyleSheets(document, results);
  CheckAnimations(document, results);
  CheckDialogs(document, results);
  CheckRanges(document, results);
  CheckDataTransfer(results);
  setTimeout([results] { results->giveUp(); }, 5000);
  StartCards(document);
  StartAnimation(document);
  StartDialogs(document);
  StartDragging(document);
  StartClipboard(document);
  StartSelection(document);
}
