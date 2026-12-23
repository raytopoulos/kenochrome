// Copyright 2026 George Raftopoulos
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

// Implementation of KenoApi.h. Each method does what the generated JavaScript
// bindings do (see out/<dir>/gen/third_party/blink/renderer/bindings/core/v8/),
// minus V8: unwrap the handle, convert the arguments, call Blink, wrap the
// result.

#include "kenochrome/api/KenoApi.h"

#include <cstdint>
#include <utility>

#include "base/no_destructor.h"

#include "kenochrome/api/keno_api_access.h"
#include "kenochrome/api/keno_api_internal.h"
#include "kenochrome/api/keno_page.h"
#include "third_party/blink/public/web/web_document.h"
#include "third_party/blink/public/web/web_local_frame.h"
#include "third_party/blink/renderer/bindings/core/v8/v8_focus_options.h"
#include "third_party/blink/renderer/bindings/core/v8/v8_scroll_behavior.h"
#include "third_party/blink/renderer/bindings/core/v8/v8_scroll_into_view_options.h"
#include "third_party/blink/renderer/bindings/core/v8/v8_scroll_logical_position.h"
#include "third_party/blink/renderer/bindings/core/v8/v8_scroll_result.h"
#include "third_party/blink/renderer/bindings/core/v8/v8_scroll_to_options.h"
#include "third_party/blink/renderer/bindings/core/v8/v8_union_node_string_trustedscript.h"
#include "third_party/blink/renderer/core/css/css_style_declaration.h"
#include "third_party/blink/renderer/core/css/media_query_list_event.h"
#include "third_party/blink/renderer/core/dom/character_data.h"
#include "third_party/blink/renderer/core/dom/container_node.h"
#include "third_party/blink/renderer/core/dom/document.h"
#include "third_party/blink/renderer/core/dom/document_fragment.h"
#include "third_party/blink/renderer/core/dom/dom_string_map.h"
#include "third_party/blink/renderer/core/dom/dom_token_list.h"
#include "third_party/blink/renderer/core/dom/element.h"
#include "third_party/blink/renderer/core/dom/element_traversal.h"
#include "third_party/blink/renderer/core/dom/events/add_event_listener_options_resolved.h"
#include "third_party/blink/renderer/core/dom/events/event.h"
#include "third_party/blink/renderer/core/dom/events/event_target.h"
#include "third_party/blink/renderer/core/dom/events/native_event_listener.h"
#include "third_party/blink/renderer/core/dom/focus_params.h"
#include "third_party/blink/renderer/core/dom/node.h"
#include "third_party/blink/renderer/core/dom/static_node_list.h"
#include "third_party/blink/renderer/core/dom/text.h"
#include "third_party/blink/renderer/core/event_interface_names.h"
#include "third_party/blink/renderer/core/events/focus_event.h"
#include "third_party/blink/renderer/core/events/input_event.h"
#include "third_party/blink/renderer/core/events/keyboard_event.h"
#include "third_party/blink/renderer/core/events/mouse_event.h"
#include "third_party/blink/renderer/core/events/pointer_event.h"
#include "third_party/blink/renderer/core/events/wheel_event.h"
#include "third_party/blink/renderer/core/geometry/dom_rect.h"
#include "third_party/blink/renderer/core/geometry/dom_rect_list.h"
#include "third_party/blink/renderer/core/html/html_element.h"
#include "third_party/blink/renderer/core/html/html_head_element.h"
#include "third_party/blink/renderer/core/html_names.h"
#include "third_party/blink/renderer/platform/bindings/exception_state.h"
#include "third_party/blink/renderer/platform/heap/collection_support/heap_vector.h"
#include "third_party/blink/renderer/platform/heap/garbage_collected.h"
#include "third_party/blink/renderer/platform/heap/member.h"
#include "third_party/blink/renderer/platform/heap/persistent.h"
#include "third_party/blink/renderer/platform/heap/prefinalizer.h"
#include "third_party/blink/renderer/platform/wtf/casting.h"
#include "third_party/blink/renderer/platform/wtf/text/atomic_string.h"
#include "third_party/blink/renderer/platform/wtf/text/wtf_string.h"
#include "third_party/blink/renderer/platform/wtf/vector.h"

namespace keno {

namespace internal {

namespace {

Owner g_current_owner = 0;

}  // namespace

Owner CurrentOwner() {
  return g_current_owner;
}

ScopedOwner::ScopedOwner(Owner owner) : previous_(g_current_owner) {
  g_current_owner = owner;
}

ScopedOwner::~ScopedOwner() {
  g_current_owner = previous_;
}

// Event listeners -------------------------------------------------------------

// Calls a C++ function each time the event fires. Blink's own C++ listeners
// derive from NativeEventListener too.
class KenoEventListener final : public blink::NativeEventListener {
  USING_PRE_FINALIZER(KenoEventListener, Release);

 public:
  KenoEventListener(EventCallback callback, Owner owner)
      : callback_(callback ? std::make_shared<EventCallback>(
                                 std::move(callback))
                           : nullptr),
        owner_(owner) {}

  void Invoke(blink::ExecutionContext*, blink::Event* event) override;

  Owner owner() const { return owner_; }

  // Drops the callback and the handles it captured. Also runs before the
  // garbage collector frees the listener (a pre-finalizer runs on the main
  // thread, where releasing handles is safe).
  void Release() { callback_ = nullptr; }

 private:
  // Shared, so a running callback can keep itself alive; see Invoke().
  std::shared_ptr<EventCallback> callback_;
  Owner owner_;
};

namespace {

// Every listener the API created, to release them when their page goes away.
std::vector<blink::WeakPersistent<KenoEventListener>>& AllListeners() {
  static base::NoDestructor<
      std::vector<blink::WeakPersistent<KenoEventListener>>>
      listeners;
  return *listeners;
}

void Register(KenoEventListener* listener) {
  auto& listeners = AllListeners();
  // Forget the ones the garbage collector freed.
  std::erase_if(listeners, [](const auto& l) { return !l; });
  listeners.emplace_back(listener);
}

}  // namespace

TargetRef::TargetRef(blink::EventTarget* t) : target(t) {}
TargetRef::~TargetRef() = default;

EventRef::EventRef(blink::Event* e) : event(e) {}
EventRef::~EventRef() = default;

StyleRef::StyleRef(blink::CSSStyleDeclaration* s, blink::ExecutionContext* c)
    : style(s), context(c) {}
StyleRef::~StyleRef() = default;

ObjectRef::ObjectRef(blink::ScriptWrappable* o) : object(o) {}
ObjectRef::~ObjectRef() = default;

ObjectHandle::ObjectHandle() = default;
ObjectHandle::~ObjectHandle() = default;
ObjectHandle::ObjectHandle(const ObjectHandle&) = default;
ObjectHandle& ObjectHandle::operator=(const ObjectHandle&) = default;

ObjectHandle::operator bool() const {
  return Access::GetObject(*this) != nullptr;
}

bool ObjectHandle::operator==(const ObjectHandle& other) const {
  return Access::GetObject(*this) == Access::GetObject(other);
}

struct ListenerRef {
  explicit ListenerRef(KenoEventListener* l) : listener(l) {}
  blink::Persistent<KenoEventListener> listener;
};

EventListener Access::WrapListener(KenoEventListener* listener) {
  EventListener handle;
  handle.ref_ = std::make_shared<ListenerRef>(listener);
  return handle;
}

KenoEventListener* Access::Get(const EventListener& handle) {
  return handle.ref_ ? handle.ref_->listener.Get() : nullptr;
}

void KenoEventListener::Invoke(blink::ExecutionContext*, blink::Event* event) {
  if (!callback_) {
    return;  // released
  }
  ScopedOwner scoped_owner(owner_);
  Event handle = Access::WrapEvent(event);
  // Hold the callback, so it survives if it releases its own listener. Copying
  // the function itself would lose what a mutable lambda changes in its
  // captures.
  std::shared_ptr<EventCallback> callback = callback_;
  (*callback)(handle);
}

DOMRect ToRect(const blink::DOMRectReadOnly& rect) {
  return DOMRect(rect.x(), rect.y(), rect.width(), rect.height());
}

blink::ScrollToOptions* ToBlink(const ScrollToOptions& options) {
  auto behavior = blink::V8ScrollBehavior::Create(ToBlink(options.behavior));
  if (!behavior) {
    return nullptr;
  }
  auto* result = blink::ScrollToOptions::Create();
  result->setBehavior(*behavior);
  if (options.left) {
    result->setLeft(*options.left);
  }
  if (options.top) {
    result->setTop(*options.top);
  }
  return result;
}

}  // namespace internal

using internal::Access;
using internal::GetAs;
using internal::GetNode;
using internal::KenoEventListener;
using internal::Page;
using internal::ToAtomic;
using internal::ToBlink;
using internal::ToStd;

namespace {

// Converts NodeOrString items into the union Blink's append(), before() and
// similar methods take. Despite the name, the union is a plain C++ class; it
// doesn't need V8. Returns false if an item is an empty handle.
bool ToUnions(const std::vector<NodeOrString>& items,
              blink::HeapVector<
                  blink::Member<blink::V8UnionNodeOrStringOrTrustedScript>>*
                  out) {
  for (const NodeOrString& item : items) {
    if (Access::IsText(item)) {
      out->push_back(
          blink::MakeGarbageCollected<blink::V8UnionNodeOrStringOrTrustedScript>(
              ToBlink(Access::TextOf(item))));
      continue;
    }
    blink::Node* node = GetNode(Access::NodeOf(item));
    if (!node) {
      return false;
    }
    out->push_back(
        blink::MakeGarbageCollected<blink::V8UnionNodeOrStringOrTrustedScript>(
            node));
  }
  return true;
}

// Calls one of blink::Node's union-taking methods (append, before...).
template <typename Method>
bool CallWithItems(blink::Node* node,
                   const std::vector<NodeOrString>& items,
                   Method method) {
  if (!node) {
    return false;
  }
  blink::HeapVector<blink::Member<blink::V8UnionNodeOrStringOrTrustedScript>>
      unions;
  if (!ToUnions(items, &unions)) {
    return false;
  }
  blink::DummyExceptionStateForTesting exception_state;
  (node->*method)(unions, exception_state);
  return !exception_state.HadException();
}

// Custom events ----------------------------------------------------------------

// A CustomEvent whose detail is a C++ value. Blink's own CustomEvent holds a
// JavaScript value, so kenochrome has its own class.
class KenoCustomEvent final : public blink::Event {
  USING_PRE_FINALIZER(KenoCustomEvent, Release);

 public:
  KenoCustomEvent(const blink::AtomicString& type,
                  const CustomEventInit& init)
      : blink::Event(type,
                     init.bubbles ? Bubbles::kYes : Bubbles::kNo,
                     init.cancelable ? Cancelable::kYes : Cancelable::kNo,
                     init.composed ? ComposedMode::kComposed
                                   : ComposedMode::kScoped),
        detail_(init.detail) {}

  static const blink::AtomicString& Name() {
    static const base::NoDestructor<blink::AtomicString> name("KenoCustomEvent");
    return *name;
  }

  const blink::AtomicString& InterfaceName() const override { return Name(); }

  const std::any& detail() const { return detail_; }

  // The detail may hold handles; drop them on the main thread.
  void Release() { detail_.reset(); }

 private:
  std::any detail_;
};

}  // namespace

// Event ---------------------------------------------------------------------

Event::Event() = default;
Event::~Event() = default;
Event::Event(const Event&) = default;
Event& Event::operator=(const Event&) = default;

Event::Event(std::string_view type, const EventInit& init)
    : ref_(std::make_shared<internal::EventRef>(
          blink::MakeGarbageCollected<blink::Event>(
              ToAtomic(type),
              init.bubbles ? blink::Event::Bubbles::kYes
                           : blink::Event::Bubbles::kNo,
              init.cancelable ? blink::Event::Cancelable::kYes
                              : blink::Event::Cancelable::kNo,
              init.composed ? blink::Event::ComposedMode::kComposed
                            : blink::Event::ComposedMode::kScoped))) {}

Event::operator bool() const {
  return Access::Get(*this) != nullptr;
}

std::string Event::type() const {
  blink::Event* e = Access::Get(*this);
  return e ? ToStd(e->type()) : std::string();
}

EventTarget Event::target() const {
  blink::Event* e = Access::Get(*this);
  return Access::Wrap<EventTarget>(e ? e->target() : nullptr);
}

EventTarget Event::currentTarget() const {
  blink::Event* e = Access::Get(*this);
  return Access::Wrap<EventTarget>(e ? e->currentTarget() : nullptr);
}

bool Event::bubbles() const {
  blink::Event* e = Access::Get(*this);
  return e && e->bubbles();
}

bool Event::cancelable() const {
  blink::Event* e = Access::Get(*this);
  return e && e->cancelable();
}

bool Event::defaultPrevented() const {
  blink::Event* e = Access::Get(*this);
  return e && e->defaultPrevented();
}

int Event::eventPhase() const {
  blink::Event* e = Access::Get(*this);
  return e ? static_cast<int>(e->eventPhase()) : 0;
}

bool Event::isTrusted() const {
  blink::Event* e = Access::Get(*this);
  return e && e->isTrusted();
}

void Event::preventDefault() const {
  if (blink::Event* e = Access::Get(*this)) {
    e->preventDefault();
  }
}

void Event::stopPropagation() const {
  if (blink::Event* e = Access::Get(*this)) {
    e->stopPropagation();
  }
}

void Event::stopImmediatePropagation() const {
  if (blink::Event* e = Access::Get(*this)) {
    e->stopImmediatePropagation();
  }
}

template <>
CustomEvent Event::as<CustomEvent>() const {
  blink::Event* e = Access::Get(*this);
  bool ok = e && e->InterfaceName() == KenoCustomEvent::Name();
  return Access::WrapEvent<CustomEvent>(ok ? e : nullptr);
}

namespace {

// Blink's MouseEvent cast refuses the classes that derive from MouseEvent.
blink::MouseEvent* GetMouse(const Event& handle) {
  blink::Event* e = Access::Get(handle);
  bool ok = e && (e->IsMouseEvent() || e->IsPointerEvent() ||
                  e->IsWheelEvent() || e->IsDragEvent());
  return ok ? static_cast<blink::MouseEvent*>(e) : nullptr;
}

blink::PointerEvent* GetPointer(const Event& handle) {
  blink::Event* e = Access::Get(handle);
  return e && e->IsPointerEvent() ? static_cast<blink::PointerEvent*>(e)
                                  : nullptr;
}

blink::WheelEvent* GetWheel(const Event& handle) {
  blink::Event* e = Access::Get(handle);
  return e && e->IsWheelEvent() ? static_cast<blink::WheelEvent*>(e) : nullptr;
}

blink::FocusEvent* GetFocus(const Event& handle) {
  blink::Event* e = Access::Get(handle);
  return e && e->IsFocusEvent() ? static_cast<blink::FocusEvent*>(e) : nullptr;
}

blink::Event* GetSubmit(const Event& handle) {
  blink::Event* e = Access::Get(handle);
  bool ok =
      e && e->InterfaceName() == blink::event_interface_names::kSubmitEvent;
  return ok ? e : nullptr;
}

blink::MediaQueryListEvent* GetMediaQueryChange(const Event& handle) {
  blink::Event* e = Access::Get(handle);
  bool ok = e && e->InterfaceName() ==
                     blink::event_interface_names::kMediaQueryListEvent;
  return ok ? static_cast<blink::MediaQueryListEvent*>(e) : nullptr;
}

}  // namespace

template <>
MouseEvent Event::as<MouseEvent>() const {
  return Access::WrapEvent<MouseEvent>(GetMouse(*this));
}

template <>
PointerEvent Event::as<PointerEvent>() const {
  return Access::WrapEvent<PointerEvent>(GetPointer(*this));
}

template <>
WheelEvent Event::as<WheelEvent>() const {
  return Access::WrapEvent<WheelEvent>(GetWheel(*this));
}

template <>
FocusEvent Event::as<FocusEvent>() const {
  return Access::WrapEvent<FocusEvent>(GetFocus(*this));
}

template <>
SubmitEvent Event::as<SubmitEvent>() const {
  return Access::WrapEvent<SubmitEvent>(GetSubmit(*this));
}

template <>
MediaQueryListEvent Event::as<MediaQueryListEvent>() const {
  return Access::WrapEvent<MediaQueryListEvent>(GetMediaQueryChange(*this));
}

template <>
KeyboardEvent Event::as<KeyboardEvent>() const {
  blink::Event* e = Access::Get(*this);
  return Access::WrapEvent<KeyboardEvent>(e && e->IsKeyboardEvent() ? e
                                                                   : nullptr);
}

template <>
InputEvent Event::as<InputEvent>() const {
  blink::Event* e = Access::Get(*this);
  return Access::WrapEvent<InputEvent>(e && e->IsInputEvent() ? e : nullptr);
}

// CustomEvent -----------------------------------------------------------------

CustomEvent::CustomEvent(std::string_view type, CustomEventInit init) {
  ref_ = std::make_shared<internal::EventRef>(
      blink::MakeGarbageCollected<KenoCustomEvent>(ToAtomic(type), init));
}

std::any CustomEvent::detail() const {
  blink::Event* e = Access::Get(*this);
  if (!e || e->InterfaceName() != KenoCustomEvent::Name()) {
    return std::any();
  }
  return static_cast<KenoCustomEvent*>(e)->detail();
}

// MouseEvent, KeyboardEvent, InputEvent -----------------------------------------

namespace {

blink::KeyboardEvent* GetKeyboard(const Event& handle) {
  return blink::DynamicTo<blink::KeyboardEvent>(Access::Get(handle));
}

blink::InputEvent* GetInput(const Event& handle) {
  blink::Event* e = Access::Get(handle);
  return e && e->IsInputEvent() ? static_cast<blink::InputEvent*>(e) : nullptr;
}

}  // namespace

#define KENO_MOUSE_GETTER(type, name, fallback) \
  type MouseEvent::name() const {               \
    blink::MouseEvent* e = GetMouse(*this);     \
    return e ? e->name() : fallback;            \
  }
KENO_MOUSE_GETTER(double, clientX, 0)
KENO_MOUSE_GETTER(double, clientY, 0)
KENO_MOUSE_GETTER(double, offsetX, 0)
KENO_MOUSE_GETTER(double, offsetY, 0)
KENO_MOUSE_GETTER(double, pageX, 0)
KENO_MOUSE_GETTER(double, pageY, 0)
KENO_MOUSE_GETTER(double, screenX, 0)
KENO_MOUSE_GETTER(double, screenY, 0)
KENO_MOUSE_GETTER(int, button, 0)
KENO_MOUSE_GETTER(unsigned, buttons, 0)
KENO_MOUSE_GETTER(int, detail, 0)
KENO_MOUSE_GETTER(bool, ctrlKey, false)
KENO_MOUSE_GETTER(bool, shiftKey, false)
KENO_MOUSE_GETTER(bool, altKey, false)
KENO_MOUSE_GETTER(bool, metaKey, false)
#undef KENO_MOUSE_GETTER

EventTarget MouseEvent::relatedTarget() const {
  blink::MouseEvent* e = GetMouse(*this);
  return Access::Wrap<EventTarget>(e ? e->relatedTarget() : nullptr);
}

int PointerEvent::pointerId() const {
  blink::PointerEvent* e = GetPointer(*this);
  return e ? static_cast<int>(e->pointerIdForBindings()) : 0;
}

std::string PointerEvent::pointerType() const {
  blink::PointerEvent* e = GetPointer(*this);
  return e ? ToStd(e->pointerType()) : std::string();
}

#define KENO_POINTER_GETTER(type, name)         \
  type PointerEvent::name() const {             \
    blink::PointerEvent* e = GetPointer(*this); \
    return e ? e->name() : type();              \
  }
KENO_POINTER_GETTER(bool, isPrimary)
KENO_POINTER_GETTER(double, pressure)
KENO_POINTER_GETTER(double, width)
KENO_POINTER_GETTER(double, height)
KENO_POINTER_GETTER(int, tiltX)
KENO_POINTER_GETTER(int, tiltY)
KENO_POINTER_GETTER(int, twist)
#undef KENO_POINTER_GETTER

#define KENO_WHEEL_GETTER(type, name)       \
  type WheelEvent::name() const {           \
    blink::WheelEvent* e = GetWheel(*this); \
    return e ? e->name() : type();          \
  }
KENO_WHEEL_GETTER(double, deltaX)
KENO_WHEEL_GETTER(double, deltaY)
KENO_WHEEL_GETTER(double, deltaZ)
KENO_WHEEL_GETTER(unsigned, deltaMode)
#undef KENO_WHEEL_GETTER

EventTarget FocusEvent::relatedTarget() const {
  blink::FocusEvent* e = GetFocus(*this);
  return Access::Wrap<EventTarget>(e ? e->relatedTarget() : nullptr);
}

Element SubmitEvent::submitter() const {
  // Blink doesn't export SubmitEvent::submitter() from its DLL; the event's
  // related target, which is virtual, is the same element.
  blink::Event* e = GetSubmit(*this);
  return Access::Wrap<EventTarget>(e ? e->relatedTarget() : nullptr)
      .as<Element>();
}

bool MediaQueryListEvent::matches() const {
  blink::MediaQueryListEvent* e = GetMediaQueryChange(*this);
  return e && e->matches();
}

std::string MediaQueryListEvent::media() const {
  blink::MediaQueryListEvent* e = GetMediaQueryChange(*this);
  return e ? ToStd(e->media()) : std::string();
}

std::string KeyboardEvent::key() const {
  blink::KeyboardEvent* e = GetKeyboard(*this);
  return e ? ToStd(e->key()) : std::string();
}

std::string KeyboardEvent::code() const {
  blink::KeyboardEvent* e = GetKeyboard(*this);
  return e ? ToStd(e->code()) : std::string();
}

#define KENO_KEYBOARD_GETTER(name)                \
  bool KeyboardEvent::name() const {              \
    blink::KeyboardEvent* e = GetKeyboard(*this); \
    return e && e->name();                        \
  }
KENO_KEYBOARD_GETTER(repeat)
KENO_KEYBOARD_GETTER(isComposing)
KENO_KEYBOARD_GETTER(ctrlKey)
KENO_KEYBOARD_GETTER(shiftKey)
KENO_KEYBOARD_GETTER(altKey)
KENO_KEYBOARD_GETTER(metaKey)
#undef KENO_KEYBOARD_GETTER

std::string InputEvent::data() const {
  blink::InputEvent* e = GetInput(*this);
  return e ? ToStd(e->data()) : std::string();
}

std::string InputEvent::inputType() const {
  blink::InputEvent* e = GetInput(*this);
  return e ? ToStd(e->inputType()) : std::string();
}

bool InputEvent::isComposing() const {
  blink::InputEvent* e = GetInput(*this);
  return e && e->isComposing();
}

// EventListener -------------------------------------------------------------

EventListener::EventListener() = default;
EventListener::~EventListener() = default;
EventListener::EventListener(const EventListener&) = default;
EventListener& EventListener::operator=(const EventListener&) = default;

EventListener::operator bool() const {
  return Access::Get(*this) != nullptr;
}

// EventTarget ---------------------------------------------------------------

EventTarget::EventTarget() = default;
EventTarget::~EventTarget() = default;
EventTarget::EventTarget(const EventTarget&) = default;
EventTarget& EventTarget::operator=(const EventTarget&) = default;

EventTarget::operator bool() const {
  return Access::Get(*this) != nullptr;
}

bool EventTarget::operator==(const EventTarget& other) const {
  return Access::Get(*this) == Access::Get(other);
}

EventListener EventTarget::addEventListener(std::string_view type,
                                            EventCallback listener,
                                            bool useCapture) const {
  return addEventListener(type, std::move(listener),
                          AddEventListenerOptions{.capture = useCapture});
}

EventListener EventTarget::addEventListener(
    std::string_view type,
    EventCallback listener,
    const AddEventListenerOptions& options) const {
  blink::EventTarget* target = Access::Get(*this);
  if (!target || !listener) {
    return EventListener();
  }
  auto* keno_listener = blink::MakeGarbageCollected<KenoEventListener>(
      std::move(listener), internal::CurrentOwner());
  blink::AddEventListenerOptionsResolved resolved;
  resolved.SetCapture(options.capture);
  resolved.SetOnce(options.once);
  if (options.passive.has_value()) {
    resolved.SetPassive(*options.passive);
  }
  target->addEventListener(ToAtomic(type), keno_listener, resolved);
  internal::Register(keno_listener);
  if (!target->ToNode() && !target->ToLocalDOMWindow()) {
    if (Page* page = Page::Current()) {
      page->Keep(target);
    }
  }
  return Access::WrapListener(keno_listener);
}

void EventTarget::removeEventListener(std::string_view type,
                                      const EventListener& listener,
                                      bool useCapture) const {
  blink::EventTarget* target = Access::Get(*this);
  KenoEventListener* keno_listener = Access::Get(listener);
  if (target && keno_listener) {
    target->removeEventListener(ToAtomic(type), keno_listener, useCapture);
  }
}

void EventTarget::removeEventListener(std::string_view type,
                                      const EventListener& listener,
                                      const EventListenerOptions& options) const {
  removeEventListener(type, listener, options.capture);
}

bool EventTarget::dispatchEvent(const Event& event) const {
  blink::EventTarget* target = Access::Get(*this);
  blink::Event* e = Access::Get(event);
  if (!target || !e) {
    return false;
  }
  // The same path as JavaScript's dispatchEvent(): isTrusted stays false.
  blink::DummyExceptionStateForTesting exception_state;
  bool not_canceled = target->dispatchEventForBindings(e, exception_state);
  return !exception_state.HadException() && not_canceled;
}

template <>
Node EventTarget::as<Node>() const {
  return Access::Wrap<Node>(GetNode(*this));
}

template <>
CharacterData EventTarget::as<CharacterData>() const {
  return Access::Wrap<CharacterData>(GetAs<blink::CharacterData>(*this));
}

template <>
Text EventTarget::as<Text>() const {
  return Access::Wrap<Text>(GetAs<blink::Text>(*this));
}

template <>
Element EventTarget::as<Element>() const {
  return Access::Wrap<Element>(GetAs<blink::Element>(*this));
}

template <>
DocumentFragment EventTarget::as<DocumentFragment>() const {
  return Access::Wrap<DocumentFragment>(GetAs<blink::DocumentFragment>(*this));
}

template <>
Document EventTarget::as<Document>() const {
  return Access::Wrap<Document>(GetAs<blink::Document>(*this));
}

// Node ----------------------------------------------------------------------

unsigned short Node::nodeType() const {
  blink::Node* n = GetNode(*this);
  return n ? static_cast<unsigned short>(n->getNodeType()) : 0;
}

std::string Node::nodeName() const {
  blink::Node* n = GetNode(*this);
  return n ? ToStd(n->nodeName()) : std::string();
}

std::string Node::textContent() const {
  blink::Node* n = GetNode(*this);
  return n ? ToStd(n->textContent()) : std::string();
}

void Node::setTextContent(std::string_view text) const {
  if (blink::Node* n = GetNode(*this)) {
    n->setTextContent(ToBlink(text));
  }
}

Node Node::parentNode() const {
  blink::Node* n = GetNode(*this);
  return Access::Wrap<Node>(n ? n->parentNode() : nullptr);
}

Element Node::parentElement() const {
  blink::Node* n = GetNode(*this);
  return Access::Wrap<Element>(n ? n->parentElement() : nullptr);
}

Document Node::ownerDocument() const {
  blink::Node* n = GetNode(*this);
  // Like JavaScript: a document has no owner document.
  return Access::Wrap<Document>(n && !n->IsDocumentNode() ? &n->GetDocument()
                                                          : nullptr);
}

std::vector<Node> Node::childNodes() const {
  std::vector<Node> result;
  blink::Node* n = GetNode(*this);
  for (blink::Node* c = n ? n->firstChild() : nullptr; c;
       c = c->nextSibling()) {
    result.push_back(Access::Wrap<Node>(c));
  }
  return result;
}

Node Node::firstChild() const {
  blink::Node* n = GetNode(*this);
  return Access::Wrap<Node>(n ? n->firstChild() : nullptr);
}

Node Node::lastChild() const {
  blink::Node* n = GetNode(*this);
  return Access::Wrap<Node>(n ? n->lastChild() : nullptr);
}

Node Node::previousSibling() const {
  blink::Node* n = GetNode(*this);
  return Access::Wrap<Node>(n ? n->previousSibling() : nullptr);
}

Node Node::nextSibling() const {
  blink::Node* n = GetNode(*this);
  return Access::Wrap<Node>(n ? n->nextSibling() : nullptr);
}

bool Node::hasChildNodes() const {
  blink::Node* n = GetNode(*this);
  return n && n->hasChildren();
}

bool Node::isConnected() const {
  blink::Node* n = GetNode(*this);
  return n && n->isConnected();
}

bool Node::contains(const Node& other) const {
  blink::Node* n = GetNode(*this);
  blink::Node* o = GetNode(other);
  return n && o && n->contains(o);
}

namespace {

// Wraps the result of a DOM change, or an empty handle if it threw.
Node Changed(blink::Node* result,
             const blink::DummyExceptionStateForTesting& exception_state) {
  return Access::Wrap<Node>(exception_state.HadException() ? nullptr : result);
}

}  // namespace

Node Node::appendChild(const Node& child) const {
  blink::Node* n = GetNode(*this);
  blink::Node* c = GetNode(child);
  if (!n || !c) {
    return Node();
  }
  blink::DummyExceptionStateForTesting exception_state;
  return Changed(n->appendChild(c, exception_state), exception_state);
}

Node Node::insertBefore(const Node& node, const Node& child) const {
  blink::Node* n = GetNode(*this);
  blink::Node* new_child = GetNode(node);
  if (!n || !new_child) {
    return Node();
  }
  blink::DummyExceptionStateForTesting exception_state;
  return Changed(n->insertBefore(new_child, GetNode(child), exception_state),
                 exception_state);
}

Node Node::removeChild(const Node& child) const {
  blink::Node* n = GetNode(*this);
  blink::Node* c = GetNode(child);
  if (!n || !c) {
    return Node();
  }
  blink::DummyExceptionStateForTesting exception_state;
  return Changed(n->removeChild(c, exception_state), exception_state);
}

Node Node::replaceChild(const Node& node, const Node& child) const {
  blink::Node* n = GetNode(*this);
  blink::Node* new_child = GetNode(node);
  blink::Node* old_child = GetNode(child);
  if (!n || !new_child || !old_child) {
    return Node();
  }
  blink::DummyExceptionStateForTesting exception_state;
  return Changed(n->replaceChild(new_child, old_child, exception_state),
                 exception_state);
}

Node Node::cloneNode(bool deep) const {
  blink::Node* n = GetNode(*this);
  if (!n) {
    return Node();
  }
  blink::DummyExceptionStateForTesting exception_state;
  return Changed(n->cloneNode(deep, exception_state), exception_state);
}

// NodeOrString -----------------------------------------------------------------

NodeOrString::NodeOrString(const Node& node) : node_(node) {}
NodeOrString::NodeOrString(std::string_view text)
    : text_(text), is_text_(true) {}
NodeOrString::NodeOrString(const char* text)
    : text_(text ? text : ""), is_text_(true) {}
NodeOrString::NodeOrString(const std::string& text)
    : text_(text), is_text_(true) {}
NodeOrString::~NodeOrString() = default;
NodeOrString::NodeOrString(const NodeOrString&) = default;
NodeOrString& NodeOrString::operator=(const NodeOrString&) = default;

// ParentNode ----------------------------------------------------------------

template <typename Self>
std::vector<Element> ParentNode<Self>::children() const {
  std::vector<Element> result;
  auto* c = GetAs<blink::ContainerNode>(static_cast<const Self&>(*this));
  if (!c) {
    return result;
  }
  for (blink::Element* e = blink::ElementTraversal::FirstChild(*c); e;
       e = blink::ElementTraversal::NextSibling(*e)) {
    result.push_back(Access::Wrap<Element>(e));
  }
  return result;
}

template <typename Self>
Element ParentNode<Self>::firstElementChild() const {
  auto* c = GetAs<blink::ContainerNode>(static_cast<const Self&>(*this));
  return Access::Wrap<Element>(c ? c->firstElementChild() : nullptr);
}

template <typename Self>
Element ParentNode<Self>::lastElementChild() const {
  auto* c = GetAs<blink::ContainerNode>(static_cast<const Self&>(*this));
  return Access::Wrap<Element>(c ? c->lastElementChild() : nullptr);
}

template <typename Self>
unsigned ParentNode<Self>::childElementCount() const {
  auto* c = GetAs<blink::ContainerNode>(static_cast<const Self&>(*this));
  return c ? c->childElementCount() : 0;
}

template <typename Self>
Element ParentNode<Self>::querySelector(std::string_view selectors) const {
  auto* c = GetAs<blink::ContainerNode>(static_cast<const Self&>(*this));
  if (!c) {
    return Element();
  }
  blink::DummyExceptionStateForTesting exception_state;
  blink::Element* result = c->QuerySelector(ToAtomic(selectors), exception_state);
  return Access::Wrap<Element>(exception_state.HadException() ? nullptr
                                                              : result);
}

template <typename Self>
std::vector<Element> ParentNode<Self>::querySelectorAll(
    std::string_view selectors) const {
  std::vector<Element> result;
  auto* c = GetAs<blink::ContainerNode>(static_cast<const Self&>(*this));
  if (!c) {
    return result;
  }
  blink::DummyExceptionStateForTesting exception_state;
  blink::StaticElementList* list =
      c->QuerySelectorAll(ToAtomic(selectors), exception_state);
  if (exception_state.HadException() || !list) {
    return result;
  }
  result.reserve(list->length());
  for (unsigned i = 0; i < list->length(); ++i) {
    result.push_back(Access::Wrap<Element>(list->item(i)));
  }
  return result;
}

template <typename Self>
bool ParentNode<Self>::appendItems(const std::vector<NodeOrString>& items) const {
  return CallWithItems(GetNode(static_cast<const Self&>(*this)), items,
                       &blink::Node::append);
}

template <typename Self>
bool ParentNode<Self>::prependItems(const std::vector<NodeOrString>& items) const {
  return CallWithItems(GetNode(static_cast<const Self&>(*this)), items,
                       &blink::Node::prepend);
}

template <typename Self>
bool ParentNode<Self>::replaceChildrenItems(
    const std::vector<NodeOrString>& items) const {
  return CallWithItems(GetNode(static_cast<const Self&>(*this)), items,
                       &blink::Node::replaceChildren);
}

// ChildNode, NonDocumentTypeChildNode, NonElementParentNode -------------------

template <typename Self>
bool ChildNode<Self>::beforeItems(const std::vector<NodeOrString>& items) const {
  return CallWithItems(GetNode(static_cast<const Self&>(*this)), items,
                       &blink::Node::before);
}

template <typename Self>
bool ChildNode<Self>::afterItems(const std::vector<NodeOrString>& items) const {
  return CallWithItems(GetNode(static_cast<const Self&>(*this)), items,
                       &blink::Node::after);
}

template <typename Self>
bool ChildNode<Self>::replaceWithItems(const std::vector<NodeOrString>& items) const {
  return CallWithItems(GetNode(static_cast<const Self&>(*this)), items,
                       &blink::Node::replaceWith);
}

template <typename Self>
void ChildNode<Self>::remove() const {
  if (blink::Node* n = GetNode(static_cast<const Self&>(*this))) {
    n->remove();
  }
}

template <typename Self>
Element NonDocumentTypeChildNode<Self>::previousElementSibling() const {
  blink::Node* n = GetNode(static_cast<const Self&>(*this));
  return Access::Wrap<Element>(n ? n->previousElementSibling() : nullptr);
}

template <typename Self>
Element NonDocumentTypeChildNode<Self>::nextElementSibling() const {
  blink::Node* n = GetNode(static_cast<const Self&>(*this));
  return Access::Wrap<Element>(n ? n->nextElementSibling() : nullptr);
}

template <typename Self>
Element NonElementParentNode<Self>::getElementById(std::string_view id) const {
  blink::Node* n = GetNode(static_cast<const Self&>(*this));
  if (auto* d = blink::DynamicTo<blink::Document>(n)) {
    return Access::Wrap<Element>(d->getElementById(ToAtomic(id)));
  }
  if (auto* c = blink::DynamicTo<blink::ContainerNode>(n)) {
    return Access::Wrap<Element>(c->getElementById(ToAtomic(id)));
  }
  return Element();
}

// The classes that include each mixin, as in the WebIDL.
template class ParentNode<Element>;
template class ParentNode<Document>;
template class ParentNode<DocumentFragment>;
template class ChildNode<Element>;
template class ChildNode<CharacterData>;
template class NonDocumentTypeChildNode<Element>;
template class NonDocumentTypeChildNode<CharacterData>;
template class NonElementParentNode<Document>;
template class NonElementParentNode<DocumentFragment>;

// CharacterData ---------------------------------------------------------------

CharacterData::CharacterData() = default;
CharacterData::~CharacterData() = default;
CharacterData::CharacterData(const CharacterData&) = default;
CharacterData& CharacterData::operator=(const CharacterData&) = default;

std::string CharacterData::data() const {
  auto* c = GetAs<blink::CharacterData>(*this);
  return c ? ToStd(c->data()) : std::string();
}

void CharacterData::setData(std::string_view data) const {
  if (auto* c = GetAs<blink::CharacterData>(*this)) {
    c->setData(ToBlink(data));
  }
}

unsigned CharacterData::length() const {
  auto* c = GetAs<blink::CharacterData>(*this);
  return c ? c->data().length() : 0;
}

// CSSStyleDeclaration -------------------------------------------------------

CSSStyleDeclaration::CSSStyleDeclaration() = default;
CSSStyleDeclaration::~CSSStyleDeclaration() = default;
CSSStyleDeclaration::CSSStyleDeclaration(const CSSStyleDeclaration&) = default;
CSSStyleDeclaration& CSSStyleDeclaration::operator=(
    const CSSStyleDeclaration&) = default;

std::string CSSStyleDeclaration::getPropertyValue(
    std::string_view property) const {
  blink::CSSStyleDeclaration* s = Access::Get(*this);
  return s ? ToStd(s->getPropertyValue(ToBlink(property))) : std::string();
}

std::string CSSStyleDeclaration::getPropertyPriority(
    std::string_view property) const {
  blink::CSSStyleDeclaration* s = Access::Get(*this);
  return s ? ToStd(s->getPropertyPriority(ToBlink(property))) : std::string();
}

bool CSSStyleDeclaration::setProperty(std::string_view property,
                                      std::string_view value,
                                      std::string_view priority) const {
  blink::CSSStyleDeclaration* s = Access::Get(*this);
  if (!s) {
    return false;
  }
  blink::DummyExceptionStateForTesting exception_state;
  s->setProperty(Access::ContextOf(*this), ToBlink(property), ToBlink(value),
                 ToBlink(priority), exception_state);
  return !exception_state.HadException();
}

std::string CSSStyleDeclaration::removeProperty(std::string_view property) const {
  blink::CSSStyleDeclaration* s = Access::Get(*this);
  if (!s) {
    return std::string();
  }
  blink::DummyExceptionStateForTesting exception_state;
  return ToStd(s->removeProperty(ToBlink(property), exception_state));
}

unsigned CSSStyleDeclaration::length() const {
  blink::CSSStyleDeclaration* s = Access::Get(*this);
  return s ? s->length() : 0;
}

std::string CSSStyleDeclaration::item(unsigned index) const {
  blink::CSSStyleDeclaration* s = Access::Get(*this);
  return s ? ToStd(s->item(index)) : std::string();
}

std::string CSSStyleDeclaration::cssText() const {
  blink::CSSStyleDeclaration* s = Access::Get(*this);
  return s ? ToStd(s->cssText()) : std::string();
}

bool CSSStyleDeclaration::setCssText(std::string_view cssText) const {
  blink::CSSStyleDeclaration* s = Access::Get(*this);
  if (!s) {
    return false;
  }
  blink::DummyExceptionStateForTesting exception_state;
  s->setCSSText(Access::ContextOf(*this), ToBlink(cssText), exception_state);
  return !exception_state.HadException();
}

// DOMTokenList --------------------------------------------------------------

namespace {

blink::Element* ElementOf(const std::shared_ptr<internal::TargetRef>& ref) {
  if (!ref) {
    return nullptr;
  }
  blink::EventTarget* target = ref->target.Get();
  return blink::DynamicTo<blink::Element>(target ? target->ToNode() : nullptr);
}

blink::DOMTokenList* ClassListOf(
    const std::shared_ptr<internal::TargetRef>& ref) {
  blink::Element* e = ElementOf(ref);
  return e ? &e->classList() : nullptr;
}

blink::Vector<blink::String> ToBlinkStrings(
    const std::vector<std::string_view>& strings) {
  blink::Vector<blink::String> result;
  for (std::string_view s : strings) {
    result.push_back(ToBlink(s));
  }
  return result;
}

}  // namespace

DOMTokenList::DOMTokenList() = default;
DOMTokenList::~DOMTokenList() = default;
DOMTokenList::DOMTokenList(const DOMTokenList&) = default;
DOMTokenList& DOMTokenList::operator=(const DOMTokenList&) = default;

unsigned DOMTokenList::length() const {
  blink::DOMTokenList* list = ClassListOf(element_);
  return list ? list->length() : 0;
}

std::string DOMTokenList::item(unsigned index) const {
  blink::DOMTokenList* list = ClassListOf(element_);
  return list ? ToStd(list->item(index)) : std::string();
}

bool DOMTokenList::contains(std::string_view token) const {
  blink::DOMTokenList* list = ClassListOf(element_);
  return list && list->contains(ToAtomic(token));
}

bool DOMTokenList::addTokens(const std::vector<std::string_view>& tokens) const {
  blink::DOMTokenList* list = ClassListOf(element_);
  if (!list) {
    return false;
  }
  blink::DummyExceptionStateForTesting exception_state;
  list->add(ToBlinkStrings(tokens), exception_state);
  return !exception_state.HadException();
}

bool DOMTokenList::removeTokens(const std::vector<std::string_view>& tokens) const {
  blink::DOMTokenList* list = ClassListOf(element_);
  if (!list) {
    return false;
  }
  blink::DummyExceptionStateForTesting exception_state;
  list->remove(ToBlinkStrings(tokens), exception_state);
  return !exception_state.HadException();
}

bool DOMTokenList::toggle(std::string_view token, std::optional<bool> force) const {
  blink::DOMTokenList* list = ClassListOf(element_);
  if (!list) {
    return false;
  }
  blink::DummyExceptionStateForTesting exception_state;
  bool present = force.has_value()
                     ? list->toggle(ToAtomic(token), *force, exception_state)
                     : list->toggle(ToAtomic(token), exception_state);
  return !exception_state.HadException() && present;
}

bool DOMTokenList::replace(std::string_view token, std::string_view newToken) const {
  blink::DOMTokenList* list = ClassListOf(element_);
  if (!list) {
    return false;
  }
  blink::DummyExceptionStateForTesting exception_state;
  bool replaced =
      list->replace(ToAtomic(token), ToAtomic(newToken), exception_state);
  return !exception_state.HadException() && replaced;
}

std::string DOMTokenList::value() const {
  blink::DOMTokenList* list = ClassListOf(element_);
  return list ? ToStd(list->value()) : std::string();
}

void DOMTokenList::setValue(std::string_view value) const {
  if (blink::DOMTokenList* list = ClassListOf(element_)) {
    list->setValue(ToAtomic(value));
  }
}

// DOMStringMap --------------------------------------------------------------

namespace {

blink::DOMStringMap* DatasetOf(
    const std::shared_ptr<internal::TargetRef>& ref) {
  blink::Element* e = ElementOf(ref);
  return e ? &e->dataset() : nullptr;
}

}  // namespace

DOMStringMap::DOMStringMap() = default;
DOMStringMap::~DOMStringMap() = default;
DOMStringMap::DOMStringMap(const DOMStringMap&) = default;
DOMStringMap& DOMStringMap::operator=(const DOMStringMap&) = default;

bool DOMStringMap::has(std::string_view name) const {
  blink::DOMStringMap* map = DatasetOf(element_);
  return map && map->Contains(ToBlink(name));
}

std::string DOMStringMap::get(std::string_view name) const {
  blink::DOMStringMap* map = DatasetOf(element_);
  return map ? ToStd(map->item(ToBlink(name))) : std::string();
}

bool DOMStringMap::set(std::string_view name, std::string_view value) const {
  blink::DOMStringMap* map = DatasetOf(element_);
  if (!map) {
    return false;
  }
  blink::DummyExceptionStateForTesting exception_state;
  map->SetItem(ToBlink(name), ToBlink(value), exception_state);
  return !exception_state.HadException();
}

void DOMStringMap::remove(std::string_view name) const {
  if (blink::DOMStringMap* map = DatasetOf(element_)) {
    map->DeleteItem(ToBlink(name));
  }
}

std::vector<std::string> DOMStringMap::keys() const {
  std::vector<std::string> result;
  blink::DOMStringMap* map = DatasetOf(element_);
  if (!map) {
    return result;
  }
  blink::Vector<blink::String> names;
  map->GetNames(names);
  for (const blink::String& name : names) {
    result.push_back(ToStd(name));
  }
  return result;
}

// Element -------------------------------------------------------------------

Element::Element() = default;
Element::~Element() = default;
Element::Element(const Element&) = default;
Element& Element::operator=(const Element&) = default;

std::string Element::tagName() const {
  auto* e = GetAs<blink::Element>(*this);
  return e ? ToStd(e->tagName()) : std::string();
}

std::string Element::id() const {
  auto* e = GetAs<blink::Element>(*this);
  return e ? ToStd(e->GetIdAttribute()) : std::string();
}

void Element::setId(std::string_view id) const {
  if (auto* e = GetAs<blink::Element>(*this)) {
    e->SetIdAttribute(ToAtomic(id));
  }
}

std::string Element::className() const {
  auto* e = GetAs<blink::Element>(*this);
  return e ? ToStd(e->GetClassAttribute()) : std::string();
}

void Element::setClassName(std::string_view className) const {
  if (auto* e = GetAs<blink::Element>(*this)) {
    e->setAttribute(blink::html_names::kClassAttr, ToAtomic(className));
  }
}

DOMTokenList Element::classList() const {
  DOMTokenList list;
  if (GetAs<blink::Element>(*this)) {
    list.element_ = ref_;
  }
  return list;
}

DOMStringMap Element::dataset() const {
  DOMStringMap map;
  if (GetAs<blink::Element>(*this)) {
    map.element_ = ref_;
  }
  return map;
}

CSSStyleDeclaration Element::style() const {
  auto* e = GetAs<blink::Element>(*this);
  return e ? Access::WrapStyle(e->style(), e->GetExecutionContext())
           : CSSStyleDeclaration();
}

std::string Element::getAttribute(std::string_view name) const {
  auto* e = GetAs<blink::Element>(*this);
  return e ? ToStd(e->getAttribute(ToAtomic(name))) : std::string();
}

bool Element::hasAttribute(std::string_view name) const {
  auto* e = GetAs<blink::Element>(*this);
  return e && e->hasAttribute(ToAtomic(name));
}

std::vector<std::string> Element::getAttributeNames() const {
  std::vector<std::string> result;
  if (auto* e = GetAs<blink::Element>(*this)) {
    for (const blink::AtomicString& name : e->getAttributeNames()) {
      result.push_back(ToStd(name));
    }
  }
  return result;
}

bool Element::setAttribute(std::string_view name, std::string_view value) const {
  auto* e = GetAs<blink::Element>(*this);
  if (!e) {
    return false;
  }
  blink::DummyExceptionStateForTesting exception_state;
  e->setAttribute(ToAtomic(name), ToAtomic(value), exception_state);
  return !exception_state.HadException();
}

void Element::removeAttribute(std::string_view name) const {
  if (auto* e = GetAs<blink::Element>(*this)) {
    e->removeAttribute(ToAtomic(name));
  }
}

bool Element::toggleAttribute(std::string_view name,
                              std::optional<bool> force) const {
  auto* e = GetAs<blink::Element>(*this);
  if (!e) {
    return false;
  }
  blink::DummyExceptionStateForTesting exception_state;
  bool present =
      force.has_value()
          ? e->toggleAttribute(ToAtomic(name), *force, exception_state)
          : e->toggleAttribute(ToAtomic(name), exception_state);
  return !exception_state.HadException() && present;
}

bool Element::matches(std::string_view selectors) const {
  auto* e = GetAs<blink::Element>(*this);
  if (!e) {
    return false;
  }
  blink::DummyExceptionStateForTesting exception_state;
  bool result = e->matches(ToAtomic(selectors), exception_state);
  return !exception_state.HadException() && result;
}

Element Element::closest(std::string_view selectors) const {
  auto* e = GetAs<blink::Element>(*this);
  if (!e) {
    return Element();
  }
  blink::DummyExceptionStateForTesting exception_state;
  blink::Element* result = e->closest(ToAtomic(selectors), exception_state);
  return Access::Wrap<Element>(exception_state.HadException() ? nullptr
                                                              : result);
}

std::string Element::innerHTML() const {
  auto* e = GetAs<blink::Element>(*this);
  return e ? ToStd(e->innerHTML()) : std::string();
}

bool Element::setInnerHTML(std::string_view html) const {
  auto* e = GetAs<blink::Element>(*this);
  if (!e) {
    return false;
  }
  blink::DummyExceptionStateForTesting exception_state;
  e->SetInnerHTMLWithoutTrustedTypes(ToBlink(html), exception_state);
  return !exception_state.HadException();
}

std::string Element::outerHTML() const {
  auto* e = GetAs<blink::Element>(*this);
  return e ? ToStd(e->outerHTML()) : std::string();
}

void Element::focus(const FocusOptions& options) const {
  auto* e = GetAs<blink::Element>(*this);
  if (!e) {
    return;
  }
  auto* blink_options = blink::FocusOptions::Create();
  blink_options->setPreventScroll(options.preventScroll);
  if (options.focusVisible) {
    blink_options->setFocusVisible(*options.focusVisible);
  }
  // Not focusForBindings(): it asks V8 which window's script is calling, and
  // crashes when no script is. This is the same without that question.
  e->Focus(blink::FocusParams(blink::SelectionBehaviorOnFocus::kRestore,
                              blink::mojom::blink::FocusType::kScript,
                              /*capabilities=*/nullptr, blink_options));
}

void Element::blur() const {
  if (auto* e = GetAs<blink::Element>(*this)) {
    e->blur();
  }
}

void Element::click() const {
  if (auto* e = GetAs<blink::HTMLElement>(*this)) {
    e->click();
  }
}

int Element::tabIndex() const {
  auto* e = GetAs<blink::Element>(*this);
  return e ? e->tabIndex() : -1;
}

void Element::setTabIndex(int index) const {
  if (auto* e = GetAs<blink::Element>(*this)) {
    e->setTabIndex(index);
  }
}

bool Element::hidden() const {
  auto* e = GetAs<blink::Element>(*this);
  return e && e->FastHasAttribute(blink::html_names::kHiddenAttr);
}

void Element::setHidden(bool hidden) const {
  if (auto* e = GetAs<blink::Element>(*this)) {
    e->SetBooleanAttribute(blink::html_names::kHiddenAttr, hidden);
  }
}

std::string Element::innerText() const {
  auto* e = GetAs<blink::HTMLElement>(*this);
  return e ? ToStd(e->innerTextForBinding()) : std::string();
}

void Element::setInnerText(std::string_view text) const {
  if (auto* e = GetAs<blink::HTMLElement>(*this)) {
    e->setInnerText(ToBlink(text));
  }
}

bool Element::setPointerCapture(int pointerId) const {
  auto* e = GetAs<blink::Element>(*this);
  if (!e) {
    return false;
  }
  blink::DummyExceptionStateForTesting exception_state;
  e->setPointerCapture(pointerId, exception_state);
  return !exception_state.HadException();
}

bool Element::releasePointerCapture(int pointerId) const {
  auto* e = GetAs<blink::Element>(*this);
  if (!e) {
    return false;
  }
  blink::DummyExceptionStateForTesting exception_state;
  e->releasePointerCapture(pointerId, exception_state);
  return !exception_state.HadException();
}

bool Element::hasPointerCapture(int pointerId) const {
  auto* e = GetAs<blink::Element>(*this);
  return e && e->hasPointerCapture(pointerId);
}

DOMRect Element::getBoundingClientRect() const {
  auto* e = GetAs<blink::Element>(*this);
  return e ? internal::ToRect(*e->GetBoundingClientRectForBinding())
           : DOMRect();
}

std::vector<DOMRect> Element::getClientRects() const {
  std::vector<DOMRect> result;
  if (auto* e = GetAs<blink::Element>(*this)) {
    blink::DOMRectList* rects = e->getClientRects();
    for (unsigned i = 0; i < rects->length(); ++i) {
      result.push_back(internal::ToRect(*rects->item(i)));
    }
  }
  return result;
}

#define KENO_MEASURE(blink_type, type, name, blink_name) \
  type Element::name() const {                           \
    auto* e = GetAs<blink::blink_type>(*this);           \
    return e ? e->blink_name() : 0;                      \
  }
KENO_MEASURE(Element, int, clientLeft, clientLeft)
KENO_MEASURE(Element, int, clientTop, clientTop)
KENO_MEASURE(Element, int, clientWidth, clientWidth)
KENO_MEASURE(Element, int, clientHeight, clientHeight)
KENO_MEASURE(HTMLElement, int, offsetLeft, offsetLeftForBinding)
KENO_MEASURE(HTMLElement, int, offsetTop, offsetTopForBinding)
KENO_MEASURE(HTMLElement, int, offsetWidth, offsetWidthForBinding)
KENO_MEASURE(HTMLElement, int, offsetHeight, offsetHeightForBinding)
KENO_MEASURE(Element, int, scrollWidth, scrollWidth)
KENO_MEASURE(Element, int, scrollHeight, scrollHeight)
KENO_MEASURE(Element, double, scrollLeft, scrollLeft)
KENO_MEASURE(Element, double, scrollTop, scrollTop)
#undef KENO_MEASURE

Element Element::offsetParent() const {
  auto* e = GetAs<blink::HTMLElement>(*this);
  return Access::Wrap<Element>(e ? e->unclosedOffsetParent() : nullptr);
}

void Element::setScrollLeft(double left) const {
  if (auto* e = GetAs<blink::Element>(*this)) {
    e->setScrollLeft(left);
  }
}

void Element::setScrollTop(double top) const {
  if (auto* e = GetAs<blink::Element>(*this)) {
    e->setScrollTop(top);
  }
}

bool Element::scrollTo(const ScrollToOptions& options) const {
  auto* e = GetAs<blink::Element>(*this);
  blink::ScrollToOptions* blink_options = ToBlink(options);
  if (!e || !blink_options) {
    return false;
  }
  e->ScrollTo(blink_options);
  return true;
}

bool Element::scrollBy(const ScrollToOptions& options) const {
  auto* e = GetAs<blink::Element>(*this);
  blink::ScrollToOptions* blink_options = ToBlink(options);
  if (!e || !blink_options) {
    return false;
  }
  // No script state: no promise. See Window::scrollTo().
  e->scrollBy(nullptr, blink_options);
  return true;
}

bool Element::scrollTo(double x, double y) const {
  return scrollTo(ScrollToOptions{.left = x, .top = y});
}

bool Element::scrollBy(double x, double y) const {
  return scrollBy(ScrollToOptions{.left = x, .top = y});
}

bool Element::scrollIntoView(const ScrollIntoViewOptions& options) const {
  auto* e = GetAs<blink::Element>(*this);
  auto behavior = blink::V8ScrollBehavior::Create(ToBlink(options.behavior));
  auto block = blink::V8ScrollLogicalPosition::Create(ToBlink(options.block));
  auto inline_position =
      blink::V8ScrollLogicalPosition::Create(ToBlink(options.inlinePosition));
  if (!e || !behavior || !block || !inline_position) {
    return false;
  }
  auto* blink_options = blink::ScrollIntoViewOptions::Create();
  blink_options->setBehavior(*behavior);
  blink_options->setBlock(*block);
  blink_options->setInlinePosition(*inline_position);
  e->scrollIntoViewWithOptions(blink_options);
  return true;
}

bool Element::scrollIntoView(bool alignToTop) const {
  return scrollIntoView(
      ScrollIntoViewOptions{.block = alignToTop ? "start" : "end"});
}

// DocumentFragment ------------------------------------------------------------

DocumentFragment::DocumentFragment() = default;
DocumentFragment::~DocumentFragment() = default;
DocumentFragment::DocumentFragment(const DocumentFragment&) = default;
DocumentFragment& DocumentFragment::operator=(const DocumentFragment&) =
    default;

// Document ------------------------------------------------------------------

Document::Document() = default;
Document::~Document() = default;
Document::Document(const Document&) = default;
Document& Document::operator=(const Document&) = default;

Element Document::createElement(std::string_view localName) const {
  auto* d = GetAs<blink::Document>(*this);
  if (!d) {
    return Element();
  }
  blink::DummyExceptionStateForTesting exception_state;
  blink::Element* result =
      d->CreateElementForBinding(ToAtomic(localName), exception_state);
  return Access::Wrap<Element>(exception_state.HadException() ? nullptr
                                                              : result);
}

Text Document::createTextNode(std::string_view data) const {
  auto* d = GetAs<blink::Document>(*this);
  return Access::Wrap<Text>(d ? d->createTextNode(ToBlink(data)) : nullptr);
}

DocumentFragment Document::createDocumentFragment() const {
  auto* d = GetAs<blink::Document>(*this);
  return Access::Wrap<DocumentFragment>(d ? d->createDocumentFragment()
                                          : nullptr);
}

Element Document::documentElement() const {
  auto* d = GetAs<blink::Document>(*this);
  return Access::Wrap<Element>(d ? d->documentElement() : nullptr);
}

Element Document::head() const {
  auto* d = GetAs<blink::Document>(*this);
  return Access::Wrap<Element>(d ? d->head() : nullptr);
}

Element Document::body() const {
  auto* d = GetAs<blink::Document>(*this);
  return Access::Wrap<Element>(d ? d->body() : nullptr);
}

std::string Document::title() const {
  auto* d = GetAs<blink::Document>(*this);
  return d ? ToStd(d->title()) : std::string();
}

void Document::setTitle(std::string_view title) const {
  if (auto* d = GetAs<blink::Document>(*this)) {
    d->setTitle(ToBlink(title));
  }
}

Window Document::defaultView() const {
  auto* d = GetAs<blink::Document>(*this);
  return Access::Wrap<Window>(d ? d->domWindow() : nullptr);
}

bool Document::hasFocus() const {
  auto* d = GetAs<blink::Document>(*this);
  return d && d->hasFocus();
}

// Entry point and page lifetime ------------------------------------------------

namespace {

internal::Owner ToOwner(const void* owner) {
  return reinterpret_cast<internal::Owner>(owner);
}

}  // namespace

void internal::RunMain(blink::WebLocalFrame* frame, const void* owner) {
  blink::WebDocument web_document = frame->GetDocument();
  // WebDocument converts to the engine's Document inside Blink (INSIDE_BLINK).
  blink::Document* document = web_document;
  if (!document) {
    return;
  }
  // BeginPage() has normally created it, and scripts may already use it.
  Page* page = Page::Get(ToOwner(owner));
  if (!page || page->window() != document->domWindow()) {
    Page::Create(ToOwner(owner), document->domWindow());
  }
  ScopedOwner scoped_owner(ToOwner(owner));
  RunDeferredScripts(ToOwner(owner));
  kenoMain(Access::Wrap<Document>(document));
  if (Page* finished = Page::Get(ToOwner(owner))) {
    finished->ShowPage();
  }
}

void internal::ReleasePage(const void* owner) {
  for (const auto& listener : AllListeners()) {
    if (listener && listener->owner() == ToOwner(owner)) {
      listener->Release();
    }
  }
  Page::Release(ToOwner(owner));
}

}  // namespace keno
