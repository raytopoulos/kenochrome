// Copyright 2026 George Raftopoulos
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

// KenoApi.h's classes for programs that use kenochrome.dll. KenoApi.h includes
// this by itself.
//
// Everything here is compiled by the program's own compiler, with its own
// standard library, and talks to the DLL through keno_c_api.h only. So the
// program and the DLL may be built with different compilers and settings.

#ifndef KENOCHROME_DLL_KENO_CLIENT_H_
#define KENOCHROME_DLL_KENO_CLIENT_H_

#include <any>
#include <cstddef>
#include <functional>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>

#include "keno_c_api.h"

#if defined(_MSC_VER) && !defined(KENO_NO_AUTO_LINK)
#pragma comment(lib, "kenochrome.dll.lib")
#endif

namespace keno {

namespace internal {

// What handles share: one reference in the DLL. Copying a handle only copies
// the std::shared_ptr to it, without calling the DLL.
template <typename CHandle, void (*Release)(CHandle*)>
struct Owned {
  explicit Owned(CHandle* h) : handle(h) {}
  Owned(const Owned&) = delete;
  Owned& operator=(const Owned&) = delete;
  ~Owned() { Release(handle); }
  CHandle* const handle;
};

struct TargetRef : Owned<KenoTarget, &keno_target_release> {
  using Owned::Owned;
};
struct EventRef : Owned<KenoEvent, &keno_event_release> {
  using Owned::Owned;
};
struct ObjectRef : Owned<KenoObject, &keno_object_release> {
  using Owned::Owned;
};
struct StyleRef : Owned<KenoStyle, &keno_style_release> {
  using Owned::Owned;
};
struct ListenerRef : Owned<KenoListener, &keno_listener_release> {
  using Owned::Owned;
};
struct ChannelRef : Owned<KenoChannel, &keno_channel_release> {
  using Owned::Owned;
};
struct MutationObserverRef
    : Owned<KenoMutationObserver, &keno_MutationObserver_release> {
  using Owned::Owned;
};
struct ResizeObserverRef
    : Owned<KenoResizeObserver, &keno_ResizeObserver_release> {
  using Owned::Owned;
};
struct IntersectionObserverRef
    : Owned<KenoIntersectionObserver, &keno_IntersectionObserver_release> {
  using Owned::Owned;
};

// Takes ownership of a handle that the DLL returned.
template <typename Ref, typename CHandle>
std::shared_ptr<Ref> ToRef(CHandle* handle) {
  return handle ? std::make_shared<Ref>(handle) : nullptr;
}

template <typename Ref>
auto RawOf(const std::shared_ptr<Ref>& ref) -> decltype(ref->handle) {
  return ref ? ref->handle : nullptr;
}

// Texts, numbers and rectangles --------------------------------------------------

inline KenoStr ToC(std::string_view text) {
  return {text.data(), text.size()};
}
inline const bool* ToC(const std::optional<bool>& value) {
  return value ? &*value : nullptr;
}
inline const double* ToC(const std::optional<double>& value) {
  return value ? &*value : nullptr;
}

inline std::string_view FromC(KenoStr text) {
  return {text.data, text.size};
}
inline DOMRect FromC(KenoRect rect) {
  return DOMRect(rect.x, rect.y, rect.width, rect.height);
}

// Handles -------------------------------------------------------------------------

struct Access {
  // The handle inside, to pass to the DLL.
  static const KenoTarget* Raw(const EventTarget& handle) {
    return RawOf(handle.ref_);
  }
  static const KenoTarget* Raw(const std::shared_ptr<TargetRef>& ref) {
    return RawOf(ref);
  }
  static const KenoEvent* Raw(const Event& handle) {
    return RawOf(handle.ref_);
  }
  static const KenoObject* Raw(const ObjectHandle& handle) {
    return RawOf(handle.ref_);
  }
  static const KenoStyle* Raw(const CSSStyleDeclaration& handle) {
    return RawOf(handle.ref_);
  }
  static const KenoListener* Raw(const EventListener& handle) {
    return RawOf(handle.ref_);
  }

  // Wraps a handle that the DLL returned.
  template <typename T>
  static T Adopt(KenoTarget* target) {
    T handle;
    static_cast<EventTarget&>(handle).ref_ = ToRef<TargetRef>(target);
    return handle;
  }
  template <typename T>
  static T Adopt(KenoEvent* event) {
    T handle;
    static_cast<Event&>(handle).ref_ = ToRef<EventRef>(event);
    return handle;
  }
  template <typename T>
  static T Adopt(KenoObject* object) {
    T handle;
    static_cast<ObjectHandle&>(handle).ref_ = ToRef<ObjectRef>(object);
    return handle;
  }
  template <typename T>
  static T Adopt(KenoStyle* style) {
    T handle;
    handle.ref_ = ToRef<StyleRef>(style);
    return handle;
  }
  static EventListener AdoptListener(KenoListener* listener) {
    EventListener handle;
    handle.ref_ = ToRef<ListenerRef>(listener);
    return handle;
  }

  // Wraps a handle that the DLL only lends to one of the program's functions.
  template <typename T>
  static T Keep(const KenoTarget* target) {
    return Adopt<T>(keno_target_retain(target));
  }
  template <typename T>
  static T Keep(const KenoObject* object) {
    return Adopt<T>(keno_object_retain(object));
  }

  // The same object, as a handle of another class.
  template <typename T>
  static T Cast(const EventTarget& other) {
    T handle;
    static_cast<EventTarget&>(handle).ref_ = other.ref_;
    return handle;
  }
  template <typename T>
  static T Cast(const Event& other) {
    T handle;
    static_cast<Event&>(handle).ref_ = other.ref_;
    return handle;
  }
  template <typename T>
  static T Cast(const ObjectHandle& other) {
    T handle;
    static_cast<ObjectHandle&>(handle).ref_ = other.ref_;
    return handle;
  }

  template <typename T, typename Ref>
  static T FromRef(std::shared_ptr<Ref> ref) {
    T handle;
    handle.ref_ = std::move(ref);
    return handle;
  }

  static ScriptContext FromC(const KenoScript& c) {
    ScriptContext script;
    script.element_ = Keep<Element>(c.element);
    script.path_ = internal::FromC(c.path);
    return script;
  }

  static KenoNodeOrString ToC(const NodeOrString& item) {
    return {item.is_text_, Raw(item.node_), internal::ToC(item.text_)};
  }

  static std::vector<Node> ToNodes(const KenoTarget* const* nodes,
                                   size_t count) {
    std::vector<Node> result;
    for (size_t i = 0; i < count; ++i) {
      result.push_back(Keep<Node>(nodes[i]));
    }
    return result;
  }

  static MutationRecord FromC(const KenoMutationRecord& c) {
    MutationRecord record;
    record.type_ = internal::FromC(c.type);
    record.target_ = Keep<Node>(c.target);
    record.added_nodes_ = ToNodes(c.addedNodes, c.addedNodesCount);
    record.removed_nodes_ = ToNodes(c.removedNodes, c.removedNodesCount);
    record.previous_sibling_ = Keep<Node>(c.previousSibling);
    record.next_sibling_ = Keep<Node>(c.nextSibling);
    record.attribute_name_ = internal::FromC(c.attributeName);
    if (c.oldValue) {
      record.old_value_ = std::string(internal::FromC(*c.oldValue));
    }
    return record;
  }

  static ResizeObserverEntry FromC(const KenoResizeObserverEntry& c) {
    auto to_sizes = [](const KenoResizeObserverSize* sizes, size_t count) {
      std::vector<ResizeObserverSize> result;
      for (size_t i = 0; i < count; ++i) {
        result.push_back({sizes[i].inlineSize, sizes[i].blockSize});
      }
      return result;
    };
    ResizeObserverEntry entry;
    entry.target_ = Keep<Element>(c.target);
    entry.content_rect_ = internal::FromC(c.contentRect);
    entry.content_box_size_ = to_sizes(c.contentBoxSize, c.contentBoxSizeCount);
    entry.border_box_size_ = to_sizes(c.borderBoxSize, c.borderBoxSizeCount);
    return entry;
  }

  static IntersectionObserverEntry FromC(
      const KenoIntersectionObserverEntry& c) {
    IntersectionObserverEntry entry;
    entry.target_ = Keep<Element>(c.target);
    entry.is_intersecting_ = c.isIntersecting;
    entry.intersection_ratio_ = c.intersectionRatio;
    entry.bounding_client_rect_ = internal::FromC(c.boundingClientRect);
    entry.intersection_rect_ = internal::FromC(c.intersectionRect);
    if (c.rootBounds) {
      entry.root_bounds_ = internal::FromC(*c.rootBounds);
    }
    entry.time_ = c.time;
    return entry;
  }
};

// Lists ---------------------------------------------------------------------------

inline KenoStr ToCItem(std::string_view text) {
  return ToC(text);
}
inline KenoStr ToCItem(const std::string& text) {
  return ToC(text);
}
inline KenoNodeOrString ToCItem(const NodeOrString& item) {
  return Access::ToC(item);
}
inline const KenoTarget* ToCItem(const EventTarget& handle) {
  return Access::Raw(handle);
}
inline const KenoObject* ToCItem(const ObjectHandle& handle) {
  return Access::Raw(handle);
}

// Points into `items`, which must outlive it.
template <typename T>
auto ToCList(const std::vector<T>& items) {
  std::vector<decltype(ToCItem(items[0]))> result;
  result.reserve(items.size());
  for (const T& item : items) {
    result.push_back(ToCItem(item));
  }
  return result;
}

// Sinks that fill what they are given. The functions called by the DLL are
// noexcept, because an exception must not reach the engine: an exception that a
// callback of the program doesn't catch ends the program.
inline KenoStrSink SinkTo(std::string* result) {
  return {result, [](void* context, KenoStr text) noexcept {
            *static_cast<std::string*>(context) = FromC(text);
          }};
}
inline KenoStrSink SinkTo(std::vector<std::string>* result) {
  return {result, [](void* context, KenoStr text) noexcept {
            static_cast<std::vector<std::string>*>(context)->emplace_back(
                FromC(text));
          }};
}
inline KenoRectSink SinkTo(std::vector<DOMRect>* result) {
  return {result, [](void* context, KenoRect rect) noexcept {
            static_cast<std::vector<DOMRect>*>(context)->push_back(FromC(rect));
          }};
}

template <typename T, typename CHandle>
void AddToList(void* context, const CHandle* handle) noexcept {
  static_cast<std::vector<T>*>(context)->push_back(Access::Keep<T>(handle));
}

// Which sink a list of handles needs depends on the class of its items.
template <typename T>
auto SinkTo(std::vector<T>* result) {
  if constexpr (std::is_base_of_v<ObjectHandle, T>) {
    return KenoObjectSink{result, &AddToList<T, KenoObject>};
  } else {
    return KenoTargetSink{result, &AddToList<T, KenoTarget>};
  }
}

// The program's functions ------------------------------------------------------------

// Frees an object of the program for the DLL.
template <typename T>
void Delete(void* object) noexcept {
  delete static_cast<T*>(object);
}

// Calls a std::function stored at `data`.
template <typename... Args>
void CallFunction(void* data, Args... args) noexcept {
  (*static_cast<std::function<void(Args...)>*>(data))(args...);
}

// For KenoCallback and the others that pass only plain values.
template <typename Callback, typename... Args>
Callback ToCallback(std::function<void(Args...)> function) {
  if (!function) {
    return {};
  }
  using Function = std::function<void(Args...)>;
  return {new Function(std::move(function)), &CallFunction<Args...>,
          &Delete<Function>};
}

inline KenoEventCallback ToEventCallback(EventCallback function) {
  if (!function) {
    return {};
  }
  return {new EventCallback(std::move(function)),
          [](void* data, const KenoEvent* event) noexcept {
            Event handle = Access::Adopt<Event>(keno_event_retain(event));
            (*static_cast<EventCallback*>(data))(handle);
          },
          &Delete<EventCallback>};
}

template <typename Entry, typename CEntry>
void AddEntries(void* context, const CEntry* entries, size_t count) noexcept {
  auto& result = *static_cast<std::vector<Entry>*>(context);
  for (size_t i = 0; i < count; ++i) {
    result.push_back(Access::FromC(entries[i]));
  }
}

template <typename Observer,
          typename Ref,
          typename Entry,
          typename CEntry,
          typename CObserver,
          CObserver* (*Retain)(const CObserver*)>
void CallObserver(void* data,
                  const CEntry* c_entries,
                  size_t count,
                  const CObserver* observer) noexcept {
  std::vector<Entry> entries;
  AddEntries<Entry>(&entries, c_entries, count);
  Observer handle = Access::FromRef<Observer>(ToRef<Ref>(Retain(observer)));
  (*static_cast<typename Observer::Callback*>(data))(entries, handle);
}

}  // namespace internal

// The conversions that KenoApi.h declares -----------------------------------------

inline Event::operator bool() const {
  return ref_ != nullptr;
}
inline EventListener::operator bool() const {
  return ref_ != nullptr;
}
inline EventTarget::operator bool() const {
  return ref_ != nullptr;
}
inline internal::ObjectHandle::operator bool() const {
  return ref_ != nullptr;
}
inline MutationObserver::operator bool() const {
  return ref_ != nullptr;
}
inline ResizeObserver::operator bool() const {
  return ref_ != nullptr;
}
inline IntersectionObserver::operator bool() const {
  return ref_ != nullptr;
}

inline bool EventTarget::operator==(const EventTarget& other) const {
  return ref_ == other.ref_ ||
         keno_target_equals(internal::RawOf(ref_), internal::RawOf(other.ref_));
}
inline bool internal::ObjectHandle::operator==(
    const ObjectHandle& other) const {
  return ref_ == other.ref_ ||
         keno_object_equals(RawOf(ref_), RawOf(other.ref_));
}

inline NodeOrString::NodeOrString(const Node& node) : node_(node) {}
inline NodeOrString::NodeOrString(std::string_view text)
    : text_(text), is_text_(true) {}
inline NodeOrString::NodeOrString(const char* text)
    : text_(text ? text : ""), is_text_(true) {}
inline NodeOrString::NodeOrString(const std::string& text)
    : text_(text), is_text_(true) {}

}  // namespace keno

#include "keno_client_dom.h"

namespace keno {

// Events ----------------------------------------------------------------------------

inline Event::Event(std::string_view type, const EventInit& init) {
  internal::CEventInit c_init(init);
  ref_ = internal::ToRef<internal::EventRef>(
      keno_Event_new(internal::ToC(type), &c_init.value));
}

inline CustomEvent::CustomEvent(std::string_view type, CustomEventInit init) {
  KenoEventInit c_init = {init.bubbles, init.cancelable, init.composed};
  ref_ = internal::ToRef<internal::EventRef>(keno_CustomEvent_new(
      internal::ToC(type), &c_init, new std::any(std::move(init.detail)),
      &internal::Delete<std::any>));
}

inline std::any CustomEvent::detail() const {
  void* detail = keno_CustomEvent_detail(internal::Access::Raw(*this));
  return detail ? *static_cast<std::any*>(detail) : std::any();
}

inline EventListener EventTarget::addEventListener(
    std::string_view type,
    EventCallback listener,
    const AddEventListenerOptions& options) const {
  internal::CAddEventListenerOptions c_options(options);
  return internal::Access::AdoptListener(keno_EventTarget_addEventListener(
      internal::Access::Raw(*this), internal::ToC(type),
      internal::ToEventCallback(std::move(listener)), &c_options.value));
}

inline EventListener EventTarget::addEventListener(std::string_view type,
                                                   EventCallback listener,
                                                   bool useCapture) const {
  AddEventListenerOptions options;
  options.capture = useCapture;
  return addEventListener(type, std::move(listener), options);
}

inline void EventTarget::removeEventListener(std::string_view type,
                                             const EventListener& listener,
                                             bool useCapture) const {
  keno_EventTarget_removeEventListener(
      internal::Access::Raw(*this), internal::ToC(type),
      internal::Access::Raw(listener), useCapture);
}

inline void EventTarget::removeEventListener(
    std::string_view type,
    const EventListener& listener,
    const EventListenerOptions& options) const {
  removeEventListener(type, listener, options.capture);
}

// Elements ----------------------------------------------------------------------------

inline DOMTokenList Element::classList() const {
  DOMTokenList list;
  list.element_ = ref_;
  return list;
}

inline DOMStringMap Element::dataset() const {
  DOMStringMap map;
  map.element_ = ref_;
  return map;
}

inline CSSStyleSheet::CSSStyleSheet(std::string_view cssText,
                                    const CSSStyleSheetInit& options) {
  internal::CCSSStyleSheetInit c_options(options);
  ref_ = internal::ToRef<internal::ObjectRef>(
      keno_CSSStyleSheet_new(internal::ToC(cssText), &c_options.value));
}

// static
inline DataTransfer DataTransfer::create() {
  return internal::Access::Adopt<DataTransfer>(keno_DataTransfer_new());
}

inline Keyframe::Keyframe(
    std::initializer_list<Properties::value_type> properties,
    const KeyframeOptions& options)
    : Keyframe(Properties(properties), options) {}

inline Keyframe::Keyframe(Properties properties, const KeyframeOptions& options)
    : properties_(std::move(properties)),
      offset_(options.offset),
      easing_(options.easing),
      composite_(options.composite) {}

inline Animation Element::animate(
    const std::vector<Keyframe>& keyframes,
    const KeyframeAnimationOptions& options) const {
  std::vector<std::vector<KenoKeyframeProperty>> properties;
  std::vector<KenoKeyframe> list;
  properties.reserve(keyframes.size());  // Its items must not move.
  for (const Keyframe& keyframe : keyframes) {
    auto& c_properties = properties.emplace_back();
    for (const auto& [name, value] : keyframe.properties()) {
      c_properties.push_back({internal::ToC(name), internal::ToC(value)});
    }
    list.push_back({c_properties.data(), c_properties.size(),
                    internal::ToC(keyframe.offset()),
                    internal::ToC(keyframe.easing()),
                    internal::ToC(keyframe.composite())});
  }
  internal::CKeyframeAnimationOptions c_options(options);
  return internal::Access::Adopt<Animation>(
      keno_Element_animate(internal::Access::Raw(*this), list.data(),
                           list.size(), &c_options.value));
}

inline Animation Element::animate(const std::vector<Keyframe>& keyframes,
                                  double duration) const {
  KeyframeAnimationOptions options;
  options.duration = duration;
  return animate(keyframes, options);
}

// Window ------------------------------------------------------------------------------

inline Clipboard Navigator::clipboard() const {
  Clipboard result;
  result.window_ = window_;
  return result;
}

inline Navigator Window::navigator() const {
  Navigator result;
  result.window_ = *this;
  return result;
}

inline int Window::setTimeout(std::function<void()> callback,
                              double delay) const {
  return keno_Window_setTimeout(
      internal::Access::Raw(*this),
      internal::ToCallback<KenoCallback>(std::move(callback)), delay);
}

inline int Window::setInterval(std::function<void()> callback,
                               double delay) const {
  return keno_Window_setInterval(
      internal::Access::Raw(*this),
      internal::ToCallback<KenoCallback>(std::move(callback)), delay);
}

inline int Window::requestAnimationFrame(
    std::function<void(double time)> callback) const {
  return keno_Window_requestAnimationFrame(
      internal::Access::Raw(*this),
      internal::ToCallback<KenoFrameCallback>(std::move(callback)));
}

inline Window window() {
  return internal::Access::Adopt<Window>(keno_window());
}
inline int setTimeout(std::function<void()> callback, double delay) {
  return window().setTimeout(std::move(callback), delay);
}
inline int setInterval(std::function<void()> callback, double delay) {
  return window().setInterval(std::move(callback), delay);
}
inline void clearTimeout(int id) {
  window().clearTimeout(id);
}
inline void clearInterval(int id) {
  window().clearInterval(id);
}
inline int requestAnimationFrame(std::function<void(double time)> callback) {
  return window().requestAnimationFrame(std::move(callback));
}
inline void cancelAnimationFrame(int id) {
  window().cancelAnimationFrame(id);
}
inline CSSStyleDeclaration getComputedStyle(const Element& element,
                                            std::string_view pseudoElement) {
  return window().getComputedStyle(element, pseudoElement);
}
inline MediaQueryList matchMedia(std::string_view query) {
  return window().matchMedia(query);
}
inline Selection getSelection() {
  return window().getSelection();
}
inline Navigator navigator() {
  return window().navigator();
}

// Threads -----------------------------------------------------------------------------

namespace internal {

// A message crosses the DLL as a pointer to the std::shared_ptr that owns it.
using Message = std::shared_ptr<void>;

inline std::shared_ptr<ChannelRef> OpenChannel(
    std::function<void(void*)> receive) {
  if (!receive) {
    return nullptr;
  }
  std::function<void(void*)> unpack =
      [receive = std::move(receive)](void* message) {
        receive(static_cast<Message*>(message)->get());
      };
  return ToRef<ChannelRef>(
      keno_channel_open(ToCallback<KenoMessageCallback>(std::move(unpack))));
}

inline bool PostToChannel(const std::shared_ptr<ChannelRef>& channel,
                          std::shared_ptr<void> message) {
  return channel &&
         keno_channel_post(channel->handle, new Message(std::move(message)),
                           &Delete<Message>);
}

inline void CloseChannel(const std::shared_ptr<ChannelRef>& channel) {
  keno_channel_close(RawOf(channel));
}

}  // namespace internal

// Observers ---------------------------------------------------------------------------

inline MutationObserver::MutationObserver(Callback callback) {
  KenoMutationCallback c_callback = {};
  if (callback) {
    c_callback = {
        new Callback(std::move(callback)),
        &internal::CallObserver<MutationObserver, internal::MutationObserverRef,
                                MutationRecord, KenoMutationRecord,
                                KenoMutationObserver,
                                &keno_MutationObserver_retain>,
        &internal::Delete<Callback>};
  }
  ref_ = internal::ToRef<internal::MutationObserverRef>(
      keno_MutationObserver_new(c_callback));
}

inline bool MutationObserver::observe(
    const Node& target,
    const MutationObserverInit& options) const {
  internal::CMutationObserverInit c_options(options);
  return keno_MutationObserver_observe(internal::RawOf(ref_),
                                       internal::Access::Raw(target),
                                       &c_options.value);
}

inline void MutationObserver::disconnect() const {
  keno_MutationObserver_disconnect(internal::RawOf(ref_));
}

inline std::vector<MutationRecord> MutationObserver::takeRecords() const {
  std::vector<MutationRecord> result;
  keno_MutationObserver_takeRecords(
      internal::RawOf(ref_),
      {&result, &internal::AddEntries<MutationRecord, KenoMutationRecord>});
  return result;
}

inline ResizeObserver::ResizeObserver(Callback callback) {
  KenoResizeCallback c_callback = {};
  if (callback) {
    c_callback = {
        new Callback(std::move(callback)),
        &internal::CallObserver<ResizeObserver, internal::ResizeObserverRef,
                                ResizeObserverEntry, KenoResizeObserverEntry,
                                KenoResizeObserver,
                                &keno_ResizeObserver_retain>,
        &internal::Delete<Callback>};
  }
  ref_ = internal::ToRef<internal::ResizeObserverRef>(
      keno_ResizeObserver_new(c_callback));
}

inline bool ResizeObserver::observe(
    const Element& target,
    const ResizeObserverOptions& options) const {
  internal::CResizeObserverOptions c_options(options);
  return keno_ResizeObserver_observe(internal::RawOf(ref_),
                                     internal::Access::Raw(target),
                                     &c_options.value);
}

inline void ResizeObserver::unobserve(const Element& target) const {
  keno_ResizeObserver_unobserve(internal::RawOf(ref_),
                                internal::Access::Raw(target));
}

inline void ResizeObserver::disconnect() const {
  keno_ResizeObserver_disconnect(internal::RawOf(ref_));
}

inline IntersectionObserver::IntersectionObserver(
    Callback callback,
    const IntersectionObserverInit& options) {
  KenoIntersectionCallback c_callback = {};
  if (callback) {
    c_callback = {
        new Callback(std::move(callback)),
        &internal::CallObserver<
            IntersectionObserver, internal::IntersectionObserverRef,
            IntersectionObserverEntry, KenoIntersectionObserverEntry,
            KenoIntersectionObserver, &keno_IntersectionObserver_retain>,
        &internal::Delete<Callback>};
  }
  internal::CIntersectionObserverInit c_options(options);
  ref_ = internal::ToRef<internal::IntersectionObserverRef>(
      keno_IntersectionObserver_new(c_callback, &c_options.value));
}

inline bool IntersectionObserver::observe(const Element& target) const {
  return keno_IntersectionObserver_observe(internal::RawOf(ref_),
                                           internal::Access::Raw(target));
}

inline void IntersectionObserver::unobserve(const Element& target) const {
  keno_IntersectionObserver_unobserve(internal::RawOf(ref_),
                                      internal::Access::Raw(target));
}

inline void IntersectionObserver::disconnect() const {
  keno_IntersectionObserver_disconnect(internal::RawOf(ref_));
}

inline std::vector<IntersectionObserverEntry>
IntersectionObserver::takeRecords() const {
  std::vector<IntersectionObserverEntry> result;
  keno_IntersectionObserver_takeRecords(
      internal::RawOf(ref_),
      {&result, &internal::AddEntries<IntersectionObserverEntry,
                                      KenoIntersectionObserverEntry>});
  return result;
}

// Scripts -------------------------------------------------------------------------

inline Document ScriptContext::document() const {
  return element_.ownerDocument();
}

inline std::string ScriptContext::source() const {
  std::string result;
  keno_script_source(internal::Access::Raw(element_),
                     internal::SinkTo(&result));
  return result;
}

inline void scripts::handle(std::string_view match, ScriptHandler handler) {
  KenoScriptCallback c_handler = {};
  if (handler) {
    c_handler = {new ScriptHandler(std::move(handler)),
                 [](void* data, const KenoScript* script) noexcept {
                   (*static_cast<ScriptHandler*>(data))(
                       internal::Access::FromC(*script));
                 },
                 &internal::Delete<ScriptHandler>};
  }
  keno_scripts_handle(internal::ToC(match), c_handler);
}

// Starting the engine --------------------------------------------------------------------

inline int run(int argc, char** argv, const LaunchOptions& options) {
  KenoRunOptions c_options = {};
  c_options.version = KENO_C_API_VERSION;
  c_options.argc = argc;
  c_options.argv = argv;
  c_options.page = internal::ToC(options.page);
  c_options.singleProcess = options.singleProcess;
  c_options.gpu = options.gpu;
  c_options.hideUntilReady = options.hideUntilReady;
  c_options.main = [](void*, const KenoTarget* document) noexcept {
    ::kenoMain(internal::Access::Keep<Document>(document));
  };
  return keno_run(&c_options);
}

}  // namespace keno

#endif  // KENOCHROME_DLL_KENO_CLIENT_H_
