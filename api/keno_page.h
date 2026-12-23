// Copyright 2026 George Raftopoulos
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

// One page's C++ side: it owns the functions the program gave to the API
// (timers, animation frames, channels, observers). Blink's objects only know
// their ids, so the functions and the DOM handles they captured are freed the
// moment the page goes away, with no cycles through the garbage collector.

#ifndef KENOCHROME_API_KENO_PAGE_H_
#define KENOCHROME_API_KENO_PAGE_H_

#include <functional>
#include <map>
#include <memory>
#include <vector>

#include "base/time/time.h"
#include "kenochrome/api/keno_api_access.h"
#include "third_party/blink/renderer/core/frame/local_dom_window.h"

namespace blink {
class HTMLScriptElement;
}

namespace keno::internal {

class Page {
 public:
  struct Timer {
    std::function<void()> callback;
    base::TimeDelta delay;
    bool repeat = false;
    int nesting = 0;  // how many timers started each other, as in the HTML spec
  };

  struct ChannelReceiver {
    std::shared_ptr<ChannelRef> channel;
    std::function<void(void*)> receive;
  };

  // An observer's callback and handle. `keep` is set while it's observing,
  // which keeps it alive without a handle in the program, as in JavaScript.
  template <typename CallbackT, typename RefT>
  struct Observer {
    using Callback = CallbackT;
    using Ref = RefT;
    std::shared_ptr<Callback> callback;
    std::weak_ptr<Ref> self;
    std::shared_ptr<Ref> keep;
  };
  template <typename Callback, typename Ref>
  using ObserverMap = std::map<int, Observer<Callback, Ref>>;

  Page(Owner owner, blink::LocalDOMWindow* window);
  Page(const Page&) = delete;
  Page& operator=(const Page&) = delete;
  ~Page();

  // Main thread only. Get() and Current() return null once the page is gone,
  // so look the page up again after running any of the program's code.
  static void Create(Owner owner, blink::LocalDOMWindow* window);
  static void Release(Owner owner);
  static Page* Get(Owner owner);
  static Page* Current() { return Get(CurrentOwner()); }
  static Page* ForWindow(const blink::LocalDOMWindow* window);

  Owner owner() const { return owner_; }
  blink::LocalDOMWindow* window() const { return window_.Get(); }

  // Keeps `target` alive as long as the page, as JavaScript does with event
  // targets outside the document that have listeners (MediaQueryList).
  void Keep(blink::EventTarget* target);

  // Ids are unique across pages and never 0.
  static int NewId();

  // Keeps the page from being drawn, until ShowPage() or the page goes away.
  void HidePage();
  void ShowPage();

  // <script defer> elements, which run before kenoMain().
  std::vector<blink::Persistent<blink::Element>> deferred_scripts;

  std::map<int, std::shared_ptr<Timer>> timers;
  std::map<int, std::shared_ptr<std::function<void(double)>>> frames;
  std::map<int, std::shared_ptr<ChannelReceiver>> channels;
  ObserverMap<MutationObserver::Callback, MutationObserverRef>
      mutation_observers;
  ObserverMap<ResizeObserver::Callback, ResizeObserverRef> resize_observers;
  ObserverMap<IntersectionObserver::Callback, IntersectionObserverRef>
      intersection_observers;

 private:
  const Owner owner_;
  blink::WeakPersistent<blink::LocalDOMWindow> window_;
  std::vector<blink::Persistent<blink::EventTarget>> kept_;
  blink::Persistent<blink::HTMLScriptElement> hiding_script_;
};

// Runs the page's <script defer> elements; see keno_scripts.cc.
void RunDeferredScripts(Owner owner);

// Removes an entry from a map before destroying it: destroying it frees the
// program's captures, which may come back and change the map.
template <typename Map>
void EraseSafely(Map& map, int id) {
  auto node = map.extract(id);
}

}  // namespace keno::internal

#endif  // KENOCHROME_API_KENO_PAGE_H_
