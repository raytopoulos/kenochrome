#include "KenoApi.h"
using namespace keno;

// Copyright 2026 George Raftopoulos
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

// Test for test/window.html: checks the window, timer, thread, form,
// measuring, style and observer parts of kenochrome's C++ API. Some results
// only come later (timers, frames, observers, threads), so the title says
// "N/M passed" once all have arrived, or after 5 seconds without them.

#include <algorithm>
#include <chrono>
#include <cmath>
#include <ctime>
#include <memory>
#include <string>
#include <thread>
#include <vector>

#include "kenochrome/test/test_pages.h"

namespace {

// Shared by the functions that report results. They are all released with the
// page, and this with them.
class Results {
 public:
  explicit Results(Document document)
      : document_(document), list_(document.getElementById("results")) {}

  void check(bool ok, const std::string& what) {
    ++total_;
    passed_ += ok;
    Element item = document_.createElement("li");
    item.classList().add(ok ? "pass" : "fail");
    item.setTextContent(what);
    list_.append(item);
  }

  // Announces a result that comes later.
  void expect(const std::string& what) { waiting_.push_back(what); }

  // Reports one; repeated reports are ignored.
  void arrive(const std::string& what, bool ok) {
    auto it = std::find(waiting_.begin(), waiting_.end(), what);
    if (it == waiting_.end()) {
      return;
    }
    waiting_.erase(it);
    check(ok, what);
    if (waiting_.empty()) {
      showTitle();
    }
  }

  // Whatever hasn't arrived by now failed.
  void giveUp() {
    for (const std::string& what : std::vector<std::string>(waiting_)) {
      arrive(what, false);
    }
  }

 private:
  void showTitle() {
    document_.setTitle("window test: " + std::to_string(passed_) + "/" +
                       std::to_string(total_) + " passed");
  }

  Document document_;
  Element list_;
  std::vector<std::string> waiting_;
  int passed_ = 0;
  int total_ = 0;
};

using SharedResults = std::shared_ptr<Results>;

// Checks that have their result at once ----------------------------------------

void CheckWindow(Document document, Results& r) {
  r.check(window() && window() == document.defaultView(),
          "window() is document.defaultView()");
  r.check(window().document() == document, "window().document()");
  r.check(window().innerWidth() > 0 && window().innerHeight() > 0,
          "innerWidth and innerHeight");
  r.check(window().devicePixelRatio() > 0, "devicePixelRatio");
  r.check(matchMedia("(min-width: 1px)").matches() &&
              !matchMedia("(max-width: 1px)").matches(),
          "matchMedia");
  r.check(matchMedia("(min-width: 1px)").media() == "(min-width: 1px)",
          "MediaQueryList.media");

  Channel<int> channel([](int) {});
  bool open = channel.postMessage(1);
  channel.close();
  r.check(open && !channel.postMessage(2), "a closed channel refuses messages");
}

void CheckMeasuring(Document document, Results& r) {
  Element box = document.getElementById("box");
  Element inner = document.getElementById("inner");
  DOMRect rect = box.getBoundingClientRect();
  r.check(rect.width() == 230 && rect.height() == 130 &&
              rect.right() - rect.left() == 230,
          "getBoundingClientRect");
  r.check(box.getClientRects().size() == 1, "getClientRects");
  r.check(box.clientWidth() == 220 && box.clientHeight() == 120 &&
              box.clientLeft() == 5 && box.clientTop() == 5,
          "clientWidth, clientHeight, clientLeft, clientTop");
  r.check(box.offsetWidth() == 230 && box.offsetHeight() == 130,
          "offsetWidth and offsetHeight");
  r.check(inner.offsetParent() == box && inner.offsetLeft() == 20 &&
              inner.offsetTop() == 30,
          "offsetParent, offsetLeft, offsetTop");

  Element scroller = document.getElementById("scroller");
  r.check(scroller.scrollHeight() == 520, "scrollHeight");
  scroller.scrollTo(0, 50);
  bool scrolled = scroller.scrollTop() == 50;
  scroller.scrollBy({.top = 25});
  r.check(scrolled && scroller.scrollTop() == 75, "scrollTo and scrollBy");
  scroller.setScrollTop(10);
  r.check(scroller.scrollTop() == 10, "setScrollTop");
  r.check(!scroller.scrollTo({.top = 0, .behavior = "sideways"}) &&
              scroller.scrollTop() == 10,
          "an unknown scroll behavior is refused");
  scroller.setScrollTop(0);

  // Scroll the page down to the box, look, and come back.
  r.check(box.scrollIntoView({.block = "center"}) && window().scrollY() > 0,
          "scrollIntoView scrolls the page");
  rect = inner.getBoundingClientRect();
  double x = rect.left() + 5;
  double y = rect.top() + 5;
  std::vector<Element> stack = document.elementsFromPoint(x, y);
  r.check(document.elementFromPoint(x, y) == inner && stack.size() > 2 &&
              stack[0] == inner && stack[1] == box,
          "elementFromPoint and elementsFromPoint");
  window().scrollTo(0, 0);
  r.check(window().scrollY() == 0, "window().scrollTo");
}

void CheckStyles(Document document, Results& r) {
  Element box = document.getElementById("box");
  CSSStyleDeclaration computed = getComputedStyle(box);
  r.check(computed.getPropertyValue("width") == "200px" &&
              computed.getPropertyValue("color") == "rgb(255, 0, 0)",
          "getComputedStyle");
  r.check(!computed.setProperty("width", "1px"), "computed style is read-only");
  r.check(getComputedStyle(box, "::before").getPropertyValue("content") ==
              "\"hi\"",
          "getComputedStyle of ::before");

  CSSStyleDeclaration style = document.createElement("div").style();
  style.setCssText("color: blue; top: 1px !important");
  r.check(style.length() == 2 && style.item(0) == "color" &&
              style.getPropertyPriority("top") == "important" &&
              style.cssText() == "color: blue; top: 1px !important;",
          "cssText, length, item, getPropertyPriority");

  Element hidden = document.createElement("div");
  hidden.setHidden(true);
  r.check(hidden.hidden() && hidden.hasAttribute("hidden"), "hidden");
}

void CheckForms(Document document, Results& r) {
  HTMLFormElement form =
      document.getElementById("form").as<HTMLFormElement>();
  HTMLInputElement text =
      document.getElementById("text").as<HTMLInputElement>();
  HTMLInputElement number =
      document.getElementById("number").as<HTMLInputElement>();
  HTMLInputElement check =
      document.getElementById("check").as<HTMLInputElement>();
  HTMLSelectElement select =
      document.getElementById("select").as<HTMLSelectElement>();
  HTMLTextAreaElement area =
      document.getElementById("area-text").as<HTMLTextAreaElement>();
  HTMLButtonElement send =
      document.getElementById("send").as<HTMLButtonElement>();
  r.check(form && text && number && check && select && area && send &&
              !form.as<HTMLInputElement>(),
          "as<T>() finds each form class");
  r.check(form.length() == 6 && form.elements().size() == 6 &&
              text.form() == form,
          "form elements and form()");
  r.check(text.type() == "text" && text.name() == "text" &&
              select.type() == "select-one" && send.type() == "submit",
          "type and name");

  // Focus.
  text.focus({.preventScroll = true});
  bool focused = document.activeElement() == text;
  text.blur();
  r.check(focused && document.activeElement() == document.body(),
          "focus, blur, activeElement");
  Element box = document.getElementById("box");
  int before = box.tabIndex();
  box.setTabIndex(3);
  r.check(before == -1 && box.tabIndex() == 3, "tabIndex");
  box.removeAttribute("tabindex");

  // Validation and submitting.
  int invalid = 0;
  int submitted = 0;
  bool right_button = false;
  EventListener on_invalid =
      text.addEventListener("invalid", [&](Event&) { ++invalid; });
  EventListener on_submit = form.addEventListener("submit", [&](Event& event) {
    event.preventDefault();  // stay on this page
    ++submitted;
    right_button = event.as<SubmitEvent>().submitter() == send;
  });
  r.check(!form.checkValidity() && invalid == 1 && text.willValidate() &&
              !text.validationMessage().empty(),
          "a required field makes the form invalid");
  text.setValue("hello");
  r.check(text.value() == "hello" && form.checkValidity(),
          "setValue makes it valid");
  r.check(form.requestSubmit(send) && submitted == 1 && right_button,
          "requestSubmit and SubmitEvent.submitter");
  r.check(!form.requestSubmit(text) && submitted == 1,
          "requestSubmit refuses a submitter that isn't a button");
  // They capture variables of this function, so remove them.
  text.removeEventListener("invalid", on_invalid);
  form.removeEventListener("submit", on_submit);

  text.setCustomValidity("no");
  bool custom = !text.checkValidity() && text.validationMessage() == "no";
  text.setCustomValidity("");
  r.check(custom && text.checkValidity(), "setCustomValidity");

  // Text selection.
  r.check(text.setSelectionRange(1, 3) && text.selectionStart() == 1u &&
              text.selectionEnd() == 3u,
          "setSelectionRange, selectionStart, selectionEnd");
  r.check(text.setRangeText("XY") && text.value() == "hXYlo", "setRangeText");
  r.check(!number.selectionStart() && !number.setSelectionRange(0, 1),
          "a number field has no text selection");

  // Each kind of control.
  r.check(number.valueAsNumber() == 5 && number.stepUp(2) &&
              number.value() == "7" && number.max() == "10",
          "valueAsNumber, stepUp, max");
  r.check(std::isnan(check.valueAsNumber()) && !check.setValueAsNumber(1),
          "valueAsNumber of a checkbox is NaN");
  int changes = 0;
  EventListener on_change =
      check.addEventListener("change", [&](Event&) { ++changes; });
  check.click();
  bool clicked = check.checked() && changes == 1;
  check.setChecked(false);
  check.removeEventListener("change", on_change);
  r.check(clicked && !check.checked() && changes == 1,
          "click() and checked; setChecked fires no event");
  select.setValue("b");
  std::vector<HTMLOptionElement> options = select.options();
  r.check(select.selectedIndex() == 1 && select.length() == 2 &&
              options.size() == 2 && options[1].selected() &&
              options[1].text() == "Banana" && options[0].value() == "a" &&
              select.selectedOptions().size() == 1,
          "select: setValue, options, selectedIndex");
  area.setValue("12345");
  r.check(area.value() == "12345" && area.textLength() == 5 &&
              area.defaultValue() == "initial",
          "textarea");
  send.setDisabled(true);
  bool disabled = send.disabled() && send.matches(":disabled");
  send.setDisabled(false);
  r.check(disabled && !send.disabled(), "disabled");

  form.reset();
  r.check(text.value().empty() && number.value() == "5" &&
              select.value() == "a" && area.value() == "initial",
          "reset");
}

// Checks whose result comes later ------------------------------------------------

void CheckTimers(SharedResults r) {
  auto order = std::make_shared<std::string>();
  r->expect("setTimeout order");
  setTimeout([r, order] {
    *order += "c";
    r->arrive("setTimeout order", *order == "abc");
  }, 60);
  setTimeout([order] { *order += "b"; }, 20);
  setTimeout([order] { *order += "a"; });
  int cleared = setTimeout([order] { *order += "x"; }, 10);
  clearTimeout(cleared);

  // A mutable lambda keeps its count from one call to the next.
  r->expect("setInterval and clearInterval");
  auto id = std::make_shared<int>(0);
  *id = setInterval([r, id, count = 0]() mutable {
    if (++count == 3) {
      clearInterval(*id);
      // Time for a fourth call, which must not come.
      setTimeout([r] { r->arrive("setInterval and clearInterval", true); }, 50);
    } else if (count > 3) {
      r->arrive("setInterval and clearInterval", false);
    }
  }, 10);

  r->expect("requestAnimationFrame");
  int canceled = requestAnimationFrame(
      [r](double) { r->arrive("requestAnimationFrame", false); });
  cancelAnimationFrame(canceled);
  requestAnimationFrame([r](double first) {
    requestAnimationFrame([r, first](double second) {
      r->arrive("requestAnimationFrame", first > 0 && second > first);
    });
  });
}

void CheckThreads(SharedResults r) {
  r->expect("Channel: 100 messages from another thread, in order");
  std::thread::id main_thread = std::this_thread::get_id();
  Channel<int> numbers([r, main_thread, next = 0](int number) mutable {
    if (number != next++ || std::this_thread::get_id() != main_thread) {
      r->arrive("Channel: 100 messages from another thread, in order", false);
    } else if (next == 100) {
      r->arrive("Channel: 100 messages from another thread, in order", true);
    }
  });
  std::thread([numbers] {
    for (int i = 0; i < 100; ++i) {
      numbers.postMessage(i);
    }
  }).detach();

  r->expect("Channel: run a function on the main thread");
  Channel<std::function<void()>> tasks(
      [](std::function<void()> task) { task(); });
  std::thread([tasks] {
    tasks.postMessage([] {
      // Runs on the main thread, so it may use the page.
      window().document().body().dataset().set("fromThread", "yes");
    });
  }).detach();
  // Look for what the function did.
  auto id = std::make_shared<int>(0);
  *id = setInterval([r, id] {
    if (window().document().body().dataset().get("fromThread") == "yes") {
      clearInterval(*id);
      r->arrive("Channel: run a function on the main thread", true);
    }
  }, 10);
}

void CheckObservers(Document document, SharedResults r) {
  Element changes = document.getElementById("changes");

  // The handle goes out of scope, but the observer stays while it observes.
  r->expect("MutationObserver");
  auto calls = std::make_shared<int>(0);
  MutationObserver observer([r, calls, changes](
                                const std::vector<MutationRecord>& records,
                                const MutationObserver& self) {
    ++*calls;
    self.disconnect();
    changes.setAttribute("title", "not reported");
    bool ok = records.size() == 3 && records[0].type() == "childList" &&
              records[0].addedNodes().size() == 1 &&
              records[1].type() == "attributes" &&
              records[1].attributeName() == "title" &&
              records[1].oldValue() == "old" &&
              records[2].type() == "characterData" &&
              records[2].target() == changes.firstChild();
    // Wait to see that disconnect() worked.
    setTimeout([r, ok, calls] { r->arrive("MutationObserver", ok && *calls == 1); },
               30);
  });
  changes.setAttribute("title", "old");
  r->check(!observer.observe(changes, {}) &&
               observer.observe(changes, {.childList = true,
                                          .subtree = true,
                                          .characterData = true,
                                          .attributeOldValue = true}),
           "MutationObserver.observe refuses empty options");
  changes.append(document.createElement("b"));
  changes.setAttribute("title", "new");
  changes.firstChild().as<Text>().setData("changed");
  r->check(*calls == 0, "mutations are reported later, not at once");

  Element resizable = document.getElementById("resizable");
  r->expect("ResizeObserver");
  ResizeObserver([r, resizable, count = 0](
                     const std::vector<ResizeObserverEntry>& entries,
                     const ResizeObserver& self) mutable {
    double width = entries[0].contentRect().width();
    if (++count == 1 && width == 100) {
      resizable.style().setProperty("width", "150px");  // reported next
      return;
    }
    self.disconnect();
    r->arrive("ResizeObserver", count == 2 && width == 150 &&
                                    entries[0].target() == resizable &&
                                    entries[0].borderBoxSize()[0].blockSize == 20);
  }).observe(resizable);

  // `far` starts below the visible part of the scroller.
  Element scroller = document.getElementById("scroller");
  Element far = document.getElementById("far");
  r->expect("IntersectionObserver and the scroll event");
  auto scrolled = std::make_shared<bool>(false);
  scroller.addEventListener("scroll", [scrolled](Event&) { *scrolled = true; });
  IntersectionObserver(
      [r, scroller, scrolled, count = 0](
          const std::vector<IntersectionObserverEntry>& entries,
          const IntersectionObserver& self) mutable {
        bool visible = entries.back().isIntersecting();
        if (++count == 1 && !visible) {
          scroller.setScrollTop(scroller.scrollHeight());
          return;
        }
        self.disconnect();
        r->arrive("IntersectionObserver and the scroll event",
                  count == 2 && visible && *scrolled &&
                      entries.back().intersectionRatio() == 1);
      },
      {.root = scroller, .threshold = {0, 1}})
      .observe(far);
}

// Demos ----------------------------------------------------------------------------

std::string Pixels(double value) {
  return std::to_string(static_cast<int>(value)) + "px";
}

void StartDemos(Document document) {
  Element clock = document.getElementById("clock");
  auto show_time = [clock] {
    std::time_t now = std::time(nullptr);
    std::tm local = {};
#if defined(_WIN32)
    localtime_s(&local, &now);
#else
    localtime_r(&now, &local);
#endif
    char text[16];
    std::strftime(text, sizeof(text), "%H:%M:%S", &local);
    clock.setTextContent(text);
  };
  show_time();
  setInterval(show_time, 500);

  Element size = document.getElementById("size");
  MediaQueryList wide = matchMedia("(min-width: 700px)");
  auto show_size = [size, wide](Event&) {
    size.setTextContent(std::to_string(window().innerWidth()) + " x " +
                        std::to_string(window().innerHeight()) +
                        (wide.matches() ? ", wide" : ", narrow"));
  };
  Event none;
  show_size(none);
  window().addEventListener("resize", show_size);
  wide.addEventListener("change", show_size);

  HTMLButtonElement work =
      document.getElementById("work").as<HTMLButtonElement>();
  Element bar = document.getElementById("bar");
  Channel<int> progress([work, bar](int percent) {
    bar.style().setProperty("width", std::to_string(percent) + "%");
    work.setDisabled(percent < 100);
  });
  work.addEventListener("click", [progress](Event&) {
    std::thread([progress] {
      for (int i = 0; i <= 100 && progress.postMessage(i); ++i) {
        std::this_thread::sleep_for(std::chrono::milliseconds(20));
      }
    }).detach();
  });

  // Each frame asks for the next one.
  Element spinner = document.getElementById("spinner");
  auto spin = std::make_shared<std::function<void(double)>>();
  std::weak_ptr<std::function<void(double)>> weak_spin = spin;
  *spin = [spinner, weak_spin](double time) {
    spinner.style().setProperty(
        "transform", "rotate(" + std::to_string(time * 0.1) + "deg)");
    if (auto next = weak_spin.lock()) {
      requestAnimationFrame([next](double t) { (*next)(t); });
    }
  };
  requestAnimationFrame([spin](double t) { (*spin)(t); });

  Element drag = document.getElementById("drag");
  auto grab = std::make_shared<std::pair<double, double>>();
  drag.addEventListener("pointerdown", [drag, grab](Event& event) {
    PointerEvent pointer = event.as<PointerEvent>();
    *grab = {pointer.clientX() - drag.offsetLeft(),
             pointer.clientY() - drag.offsetTop()};
    drag.setPointerCapture(pointer.pointerId());
  });
  drag.addEventListener("pointermove", [drag, grab](Event& event) {
    PointerEvent pointer = event.as<PointerEvent>();
    if (drag.hasPointerCapture(pointer.pointerId())) {
      drag.style().setProperty("left", Pixels(pointer.clientX() - grab->first));
      drag.style().setProperty("top", Pixels(pointer.clientY() - grab->second));
    }
  });
  drag.addEventListener("wheel", [drag](Event& event) {
    event.preventDefault();  // don't scroll the page
    double step = event.as<WheelEvent>().deltaY() < 0 ? 10 : -10;
    double side = std::clamp(drag.offsetWidth() + step, 20.0, 150.0);
    drag.style().setProperty("width", Pixels(side));
    drag.style().setProperty("height", Pixels(side));
  }, {.passive = false});

  HTMLInputElement who = document.getElementById("who").as<HTMLInputElement>();
  Element greeting = document.getElementById("greeting");
  document.getElementById("greet").addEventListener(
      "submit", [who, greeting](Event& event) {
        event.preventDefault();
        greeting.setTextContent("Hello, " + who.value() + "!");
        who.select();
      });
}

}  // namespace

void RunWindowTest(Document document) {
  if (!document.getElementById("greet")) {
    return;  // Another page: nothing to do.
  }
  auto results = std::make_shared<Results>(document);
  CheckWindow(document, *results);
  CheckMeasuring(document, *results);
  CheckStyles(document, *results);
  CheckForms(document, *results);
  CheckTimers(results);
  CheckThreads(results);
  CheckObservers(document, results);
  setTimeout([results] { results->giveUp(); }, 5000);
  document.setTitle("window test: waiting");
  StartDemos(document);
}
