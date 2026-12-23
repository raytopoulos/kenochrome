// Copyright 2026 George Raftopoulos
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

// Implementation of KenoApi.h's Window, timers, animation frames, media
// queries and channels.

#include <algorithm>
#include <cmath>
#include <utility>

#include "base/auto_reset.h"
#include "base/functional/bind.h"
#include "base/location.h"
#include "base/no_destructor.h"
#include "base/synchronization/lock.h"
#include "base/task/single_thread_task_runner.h"
#include "kenochrome/api/keno_page.h"
#include "third_party/blink/public/platform/task_type.h"
#include "third_party/blink/renderer/bindings/core/v8/v8_scroll_result.h"
#include "third_party/blink/renderer/bindings/core/v8/v8_scroll_to_options.h"
#include "third_party/blink/renderer/core/animation/animation.h"
#include "third_party/blink/renderer/core/css/media_query_list.h"
#include "third_party/blink/renderer/core/dom/document.h"
#include "third_party/blink/renderer/core/dom/frame_request_callback_collection.h"
#include "third_party/blink/renderer/core/event_target_names.h"

namespace keno {

namespace internal {

// A channel's end in the threads that send. Everything here may be used from
// any thread; `runner` only under the lock.
struct ChannelRef {
  ChannelRef(Owner o, int i, scoped_refptr<base::SingleThreadTaskRunner> r)
      : owner(o), id(i), runner(std::move(r)) {}

  const Owner owner;
  const int id;
  base::Lock lock;
  scoped_refptr<base::SingleThreadTaskRunner> runner;  // null once closed
};

// Page ------------------------------------------------------------------------

namespace {

std::map<Owner, std::unique_ptr<Page>>& Pages() {
  static base::NoDestructor<std::map<Owner, std::unique_ptr<Page>>> pages;
  return *pages;
}

}  // namespace

Page::Page(Owner owner, blink::LocalDOMWindow* window)
    : owner_(owner), window_(window) {}

Page::~Page() {
  ShowPage();
  for (auto& [id, receiver] : channels) {
    base::AutoLock lock(receiver->channel->lock);
    receiver->channel->runner = nullptr;
  }
}

// static
void Page::Create(Owner owner, blink::LocalDOMWindow* window) {
  Release(owner);
  Pages()[owner] = std::make_unique<Page>(owner, window);
}

// static
void Page::Release(Owner owner) {
  // Out of the map first: destroying the program's functions may run its code.
  auto node = Pages().extract(owner);
}

// static
Page* Page::Get(Owner owner) {
  auto it = Pages().find(owner);
  return it == Pages().end() ? nullptr : it->second.get();
}

// static
Page* Page::ForWindow(const blink::LocalDOMWindow* window) {
  for (auto& [owner, page] : Pages()) {
    if (window && page->window() == window) {
      return page.get();
    }
  }
  return nullptr;
}

void Page::Keep(blink::EventTarget* target) {
  // Animations only need it until they end: programs may start many.
  std::erase_if(kept_, [](const auto& kept) {
    if (kept->InterfaceName() != blink::event_target_names::kAnimation) {
      return false;
    }
    return !static_cast<blink::Animation*>(kept.Get())->HasPendingActivity();
  });
  for (const auto& kept : kept_) {
    if (kept.Get() == target) {
      return;
    }
  }
  kept_.emplace_back(target);
}

// static
int Page::NewId() {
  static int last_id = 0;
  return ++last_id;
}

// Timers ----------------------------------------------------------------------

namespace {

// The HTML spec's timer rules: after 5 timers that start each other, the delay
// is at least 4 ms.
constexpr int kMaxTimerNesting = 5;
constexpr base::TimeDelta kMinNestedDelay = base::Milliseconds(4);

int g_timer_nesting = 0;

void FireTimer(Owner owner, int id);

// The frame's own task queue: it is paused and throttled with the page, and
// drops its tasks when the page goes away.
void PostTimer(Page& page, int id, const Page::Timer& timer) {
  blink::LocalDOMWindow* window = page.window();
  if (!window) {
    return;
  }
  base::TimeDelta delay = timer.delay;
  blink::TaskType type = blink::TaskType::kJavascriptTimerDelayedLowNesting;
  if (timer.nesting >= kMaxTimerNesting) {
    delay = std::max(delay, kMinNestedDelay);
    type = blink::TaskType::kJavascriptTimerDelayedHighNesting;
  } else if (delay.is_zero()) {
    type = blink::TaskType::kJavascriptTimerImmediate;
  }
  window->GetTaskRunner(type)->PostDelayedTask(
      FROM_HERE, base::BindOnce(&FireTimer, page.owner(), id), delay);
}

void FireTimer(Owner owner, int id) {
  Page* page = Page::Get(owner);
  if (!page) {
    return;
  }
  auto it = page->timers.find(id);
  if (it == page->timers.end()) {
    return;  // cleared
  }
  std::shared_ptr<Page::Timer> timer = it->second;
  if (!timer->repeat) {
    page->timers.erase(it);
  }
  {
    ScopedOwner scoped_owner(owner);
    base::AutoReset<int> nesting(&g_timer_nesting, timer->nesting);
    timer->callback();
  }
  // The callback may have cleared the interval or ended the page.
  page = Page::Get(owner);
  if (timer->repeat && page && page->timers.contains(id)) {
    timer->nesting = std::min(timer->nesting + 1, kMaxTimerNesting);
    PostTimer(*page, id, *timer);
  }
}

int StartTimer(Page* page,
               std::function<void()> callback,
               double delay,
               bool repeat) {
  if (!page || !callback) {
    return 0;
  }
  // As in JavaScript: NaN, infinite and negative delays mean 0.
  if (!std::isfinite(delay) || delay < 0) {
    delay = 0;
  }
  auto timer = std::make_shared<Page::Timer>();
  timer->callback = std::move(callback);
  timer->delay = base::Milliseconds(delay);
  timer->repeat = repeat;
  timer->nesting = std::min(g_timer_nesting + 1, kMaxTimerNesting);
  int id = Page::NewId();
  page->timers[id] = timer;
  PostTimer(*page, id, *timer);
  return id;
}

// Animation frames --------------------------------------------------------------

class KenoFrameCallback final : public blink::FrameCallback {
 public:
  explicit KenoFrameCallback(Owner owner) : owner_(owner) {}

  void Invoke(double time) override {
    Page* page = Page::Get(owner_);
    if (!page) {
      return;
    }
    auto node = page->frames.extract(Id());
    if (!node.empty()) {
      ScopedOwner scoped_owner(owner_);
      (*node.mapped())(time);
    }
  }

 private:
  const Owner owner_;
};

// Channels ----------------------------------------------------------------------

void Deliver(std::shared_ptr<ChannelRef> channel,
             std::shared_ptr<void> message) {
  Page* page = Page::Get(channel->owner);
  if (!page) {
    return;
  }
  auto it = page->channels.find(channel->id);
  if (it == page->channels.end()) {
    return;  // closed
  }
  {
    base::AutoLock lock(channel->lock);
    if (!channel->runner) {
      return;  // closed, and ForgetChannel() is on its way
    }
  }
  std::shared_ptr<Page::ChannelReceiver> receiver = it->second;
  ScopedOwner scoped_owner(channel->owner);
  receiver->receive(message.get());
}

// Frees the receiving function, on the main thread.
void ForgetChannel(Owner owner, int id) {
  if (Page* page = Page::Get(owner)) {
    EraseSafely(page->channels, id);
  }
}

}  // namespace

std::shared_ptr<ChannelRef> OpenChannel(std::function<void(void*)> receive) {
  Page* page = Page::Current();
  if (!page || !page->window()) {
    return nullptr;
  }
  auto channel = std::make_shared<ChannelRef>(
      page->owner(), Page::NewId(),
      page->window()->GetTaskRunner(blink::TaskType::kPostedMessage));
  auto receiver = std::make_shared<Page::ChannelReceiver>();
  receiver->channel = channel;
  receiver->receive = std::move(receive);
  page->channels[channel->id] = std::move(receiver);
  return channel;
}

bool PostToChannel(const std::shared_ptr<ChannelRef>& channel,
                   std::shared_ptr<void> message) {
  if (!channel) {
    return false;
  }
  base::AutoLock lock(channel->lock);
  return channel->runner &&
         channel->runner->PostTask(
             FROM_HERE, base::BindOnce(&Deliver, channel, std::move(message)));
}

void CloseChannel(const std::shared_ptr<ChannelRef>& channel) {
  if (!channel) {
    return;
  }
  base::AutoLock lock(channel->lock);
  if (channel->runner) {
    channel->runner->PostTask(
        FROM_HERE, base::BindOnce(&ForgetChannel, channel->owner, channel->id));
    channel->runner = nullptr;
  }
}

}  // namespace internal

using internal::Access;
using internal::Page;
using internal::ToBlink;
using internal::ToStd;

// MediaQueryList ----------------------------------------------------------------

namespace {

blink::MediaQueryList* GetMediaQueryList(const EventTarget& handle) {
  blink::EventTarget* target = Access::Get(handle);
  bool ok = target && target->InterfaceName() ==
                          blink::event_target_names::kMediaQueryList;
  return ok ? static_cast<blink::MediaQueryList*>(target) : nullptr;
}

blink::LocalDOMWindow* GetWindow(const EventTarget& handle) {
  blink::EventTarget* target = Access::Get(handle);
  return target ? target->ToLocalDOMWindow() : nullptr;
}

}  // namespace

template <>
MediaQueryList EventTarget::as<MediaQueryList>() const {
  return Access::Wrap<MediaQueryList>(GetMediaQueryList(*this));
}

bool MediaQueryList::matches() const {
  blink::MediaQueryList* list = GetMediaQueryList(*this);
  return list && list->matches();
}

std::string MediaQueryList::media() const {
  blink::MediaQueryList* list = GetMediaQueryList(*this);
  return list ? ToStd(list->media()) : std::string();
}

// Window ------------------------------------------------------------------------

template <>
Window EventTarget::as<Window>() const {
  return Access::Wrap<Window>(GetWindow(*this));
}

Document Window::document() const {
  blink::LocalDOMWindow* w = GetWindow(*this);
  return Access::Wrap<Document>(w ? w->document() : nullptr);
}

#define KENO_WINDOW_GETTER(type, name)           \
  type Window::name() const {                    \
    blink::LocalDOMWindow* w = GetWindow(*this); \
    return w ? w->name() : 0;                    \
  }
KENO_WINDOW_GETTER(int, innerWidth)
KENO_WINDOW_GETTER(int, innerHeight)
KENO_WINDOW_GETTER(int, outerWidth)
KENO_WINDOW_GETTER(int, outerHeight)
KENO_WINDOW_GETTER(double, devicePixelRatio)
KENO_WINDOW_GETTER(double, scrollX)
KENO_WINDOW_GETTER(double, scrollY)
#undef KENO_WINDOW_GETTER

// Blink's scrolling methods return a promise for JavaScript. Without a script
// state they skip it; Blink's own setScrollTop() calls them this way too.
bool Window::scrollTo(const ScrollToOptions& options) const {
  blink::LocalDOMWindow* w = GetWindow(*this);
  blink::ScrollToOptions* blink_options = ToBlink(options);
  if (!w || !blink_options) {
    return false;
  }
  w->scrollTo(nullptr, blink_options);
  return true;
}

bool Window::scrollBy(const ScrollToOptions& options) const {
  blink::LocalDOMWindow* w = GetWindow(*this);
  blink::ScrollToOptions* blink_options = ToBlink(options);
  if (!w || !blink_options) {
    return false;
  }
  w->scrollBy(nullptr, blink_options);
  return true;
}

bool Window::scrollTo(double x, double y) const {
  return scrollTo(ScrollToOptions{.left = x, .top = y});
}

bool Window::scrollBy(double x, double y) const {
  return scrollBy(ScrollToOptions{.left = x, .top = y});
}

CSSStyleDeclaration Window::getComputedStyle(
    const Element& element,
    std::string_view pseudoElement) const {
  blink::LocalDOMWindow* w = GetWindow(*this);
  auto* e = internal::GetAs<blink::Element>(element);
  if (!w || !e) {
    return CSSStyleDeclaration();
  }
  return Access::WrapStyle(
      w->getComputedStyle(e, pseudoElement.empty() ? blink::String()
                                                   : ToBlink(pseudoElement)),
      w);
}

MediaQueryList Window::matchMedia(std::string_view query) const {
  blink::LocalDOMWindow* w = GetWindow(*this);
  return Access::Wrap<MediaQueryList>(w ? w->matchMedia(ToBlink(query))
                                        : nullptr);
}

int Window::setTimeout(std::function<void()> callback, double delay) const {
  return internal::StartTimer(Page::ForWindow(GetWindow(*this)),
                              std::move(callback), delay, /*repeat=*/false);
}

int Window::setInterval(std::function<void()> callback, double delay) const {
  return internal::StartTimer(Page::ForWindow(GetWindow(*this)),
                              std::move(callback), delay, /*repeat=*/true);
}

void Window::clearTimeout(int id) const {
  if (Page* page = Page::ForWindow(GetWindow(*this))) {
    internal::EraseSafely(page->timers, id);
  }
}

void Window::clearInterval(int id) const {
  clearTimeout(id);  // the same ids, as in JavaScript
}

int Window::requestAnimationFrame(
    std::function<void(double time)> callback) const {
  blink::LocalDOMWindow* w = GetWindow(*this);
  Page* page = Page::ForWindow(w);
  if (!page || !callback) {
    return 0;
  }
  int id = w->document()->RequestAnimationFrame(
      blink::MakeGarbageCollected<internal::KenoFrameCallback>(page->owner()),
      blink::FrameCallbackType::kWebExposed);
  page->frames[id] =
      std::make_shared<std::function<void(double)>>(std::move(callback));
  return id;
}

void Window::cancelAnimationFrame(int id) const {
  blink::LocalDOMWindow* w = GetWindow(*this);
  Page* page = Page::ForWindow(w);
  if (page && page->frames.contains(id)) {
    w->document()->CancelAnimationFrame(id,
                                        blink::FrameCallbackType::kWebExposed);
    internal::EraseSafely(page->frames, id);
  }
}

// Global functions ----------------------------------------------------------------

Window window() {
  Page* page = Page::Current();
  return Access::Wrap<Window>(page ? page->window() : nullptr);
}

int setTimeout(std::function<void()> callback, double delay) {
  return window().setTimeout(std::move(callback), delay);
}

int setInterval(std::function<void()> callback, double delay) {
  return window().setInterval(std::move(callback), delay);
}

void clearTimeout(int id) {
  window().clearTimeout(id);
}

void clearInterval(int id) {
  window().clearInterval(id);
}

int requestAnimationFrame(std::function<void(double time)> callback) {
  return window().requestAnimationFrame(std::move(callback));
}

void cancelAnimationFrame(int id) {
  window().cancelAnimationFrame(id);
}

CSSStyleDeclaration getComputedStyle(const Element& element,
                                     std::string_view pseudoElement) {
  return window().getComputedStyle(element, pseudoElement);
}

MediaQueryList matchMedia(std::string_view query) {
  return window().matchMedia(query);
}

}  // namespace keno
