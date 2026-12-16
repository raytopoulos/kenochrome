// Copyright 2026 George Raftopoulos
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

// Implementation of KenoApi.h. Each method does what the generated JavaScript
// bindings do (see out/<dir>/gen/third_party/blink/renderer/bindings/core/v8/),
// minus V8: unwrap the handle, convert the arguments, call Blink, wrap the
// result.

#include "kenochrome/api/KenoApi.h"

#include <utility>

#include "kenochrome/api/keno_api_internal.h"
#include "third_party/blink/public/web/web_document.h"
#include "third_party/blink/public/web/web_local_frame.h"
#include "third_party/blink/renderer/core/css/css_style_declaration.h"
#include "third_party/blink/renderer/core/dom/container_node.h"
#include "third_party/blink/renderer/core/dom/document.h"
#include "third_party/blink/renderer/core/dom/element.h"
#include "third_party/blink/renderer/core/dom/events/event.h"
#include "third_party/blink/renderer/core/dom/events/event_target.h"
#include "third_party/blink/renderer/core/dom/events/native_event_listener.h"
#include "third_party/blink/renderer/core/dom/node.h"
#include "third_party/blink/renderer/core/html/html_element.h"
#include "third_party/blink/renderer/platform/bindings/exception_state.h"
#include "third_party/blink/renderer/platform/heap/garbage_collected.h"
#include "third_party/blink/renderer/platform/heap/persistent.h"
#include "third_party/blink/renderer/platform/wtf/casting.h"
#include "third_party/blink/renderer/platform/wtf/text/atomic_string.h"
#include "third_party/blink/renderer/platform/wtf/text/wtf_string.h"

namespace keno {
namespace internal {

// A Persistent is a root for Blink's garbage collector: while a handle
// exists, the object it points to is not collected.
struct TargetRef {
  explicit TargetRef(blink::EventTarget* t) : target(t) {}
  blink::Persistent<blink::EventTarget> target;
};

struct EventRef {
  explicit EventRef(blink::Event* e) : event(e) {}
  blink::Persistent<blink::Event> event;
};

struct Access {
  template <typename T>
  static T Wrap(blink::EventTarget* target) {
    T handle;
    if (target) {
      static_cast<EventTarget&>(handle).ref_ =
          std::make_shared<TargetRef>(target);
    }
    return handle;
  }

  static Event WrapEvent(blink::Event* event) {
    Event handle;
    if (event) {
      handle.ref_ = std::make_shared<EventRef>(event);
    }
    return handle;
  }

  static blink::EventTarget* Get(const EventTarget& handle) {
    const auto& ref = handle.ref_;
    return ref ? ref->target.Get() : nullptr;
  }

  static blink::Event* Get(const Event& handle) {
    return handle.ref_ ? handle.ref_->event.Get() : nullptr;
  }
};

}  // namespace internal

namespace {

using internal::Access;

blink::String ToBlink(std::string_view s) {
  return blink::String::FromUtf8(s);
}

blink::AtomicString ToAtomic(std::string_view s) {
  return blink::AtomicString(ToBlink(s));
}

std::string ToStd(const blink::String& s) {
  return s.Utf8();
}

std::string ToStd(const blink::AtomicString& s) {
  return s.GetString().Utf8();
}

blink::Node* GetNode(const EventTarget& handle) {
  blink::EventTarget* target = Access::Get(handle);
  return target ? target->ToNode() : nullptr;
}

template <typename T>
T* GetAs(const EventTarget& handle) {
  return blink::DynamicTo<T>(GetNode(handle));
}

// Calls a C++ function each time the event fires. Blink's own C++ listeners
// derive from NativeEventListener too.
class KenoEventListener final : public blink::NativeEventListener {
 public:
  explicit KenoEventListener(EventCallback callback)
      : callback_(std::move(callback)) {}

  void Invoke(blink::ExecutionContext*, blink::Event* event) override {
    Event handle = Access::WrapEvent(event);
    callback_(handle);
  }

 private:
  EventCallback callback_;
};

}  // namespace

// Event ---------------------------------------------------------------------

Event::Event() = default;
Event::~Event() = default;
Event::Event(const Event&) = default;
Event& Event::operator=(const Event&) = default;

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

void Event::preventDefault() {
  if (blink::Event* e = Access::Get(*this)) {
    e->preventDefault();
  }
}

void Event::stopPropagation() {
  if (blink::Event* e = Access::Get(*this)) {
    e->stopPropagation();
  }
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

void EventTarget::addEventListener(std::string_view type,
                                   EventCallback listener,
                                   bool useCapture) {
  blink::EventTarget* target = Access::Get(*this);
  if (!target || !listener) {
    return;
  }
  target->addEventListener(
      ToAtomic(type),
      blink::MakeGarbageCollected<KenoEventListener>(std::move(listener)),
      useCapture);
}

template <>
Node EventTarget::as<Node>() const {
  return Access::Wrap<Node>(GetNode(*this));
}

template <>
Element EventTarget::as<Element>() const {
  return Access::Wrap<Element>(GetAs<blink::Element>(*this));
}

template <>
Document EventTarget::as<Document>() const {
  return Access::Wrap<Document>(GetAs<blink::Document>(*this));
}

// Node ----------------------------------------------------------------------

std::string Node::nodeName() const {
  blink::Node* n = GetNode(*this);
  return n ? ToStd(n->nodeName()) : std::string();
}

std::string Node::textContent() const {
  blink::Node* n = GetNode(*this);
  return n ? ToStd(n->textContent()) : std::string();
}

void Node::setTextContent(std::string_view text) {
  if (blink::Node* n = GetNode(*this)) {
    n->setTextContent(ToBlink(text));
  }
}

Node Node::parentNode() const {
  blink::Node* n = GetNode(*this);
  return Access::Wrap<Node>(n ? n->parentNode() : nullptr);
}

Document Node::ownerDocument() const {
  blink::Node* n = GetNode(*this);
  // Like JavaScript: a document has no owner document.
  return Access::Wrap<Document>(n && !n->IsDocumentNode() ? &n->GetDocument()
                                                          : nullptr);
}

Node Node::appendChild(const Node& child) {
  blink::Node* n = GetNode(*this);
  blink::Node* c = GetNode(child);
  if (!n || !c) {
    return Node();
  }
  blink::DummyExceptionStateForTesting exception_state;
  blink::Node* result = n->appendChild(c, exception_state);
  if (exception_state.HadException()) {
    return Node();
  }
  return Access::Wrap<Node>(result);
}

// CSSStyleDeclaration -------------------------------------------------------

namespace {

blink::CSSStyleDeclaration* GetStyle(
    const std::shared_ptr<internal::TargetRef>& element,
    blink::Element** element_out) {
  if (!element) {
    return nullptr;
  }
  blink::EventTarget* target = element->target.Get();
  auto* e = blink::DynamicTo<blink::Element>(target ? target->ToNode() : nullptr);
  if (!e) {
    return nullptr;
  }
  if (element_out) {
    *element_out = e;
  }
  return e->style();
}

}  // namespace

CSSStyleDeclaration::CSSStyleDeclaration() = default;
CSSStyleDeclaration::~CSSStyleDeclaration() = default;
CSSStyleDeclaration::CSSStyleDeclaration(const CSSStyleDeclaration&) = default;
CSSStyleDeclaration& CSSStyleDeclaration::operator=(
    const CSSStyleDeclaration&) = default;

std::string CSSStyleDeclaration::getPropertyValue(
    std::string_view property) const {
  blink::CSSStyleDeclaration* style = GetStyle(element_, nullptr);
  return style ? ToStd(style->getPropertyValue(ToBlink(property)))
               : std::string();
}

bool CSSStyleDeclaration::setProperty(std::string_view property,
                                      std::string_view value,
                                      std::string_view priority) {
  blink::Element* e = nullptr;
  blink::CSSStyleDeclaration* style = GetStyle(element_, &e);
  if (!style) {
    return false;
  }
  blink::DummyExceptionStateForTesting exception_state;
  style->setProperty(e->GetExecutionContext(), ToBlink(property),
                     ToBlink(value), ToBlink(priority), exception_state);
  return !exception_state.HadException();
}

std::string CSSStyleDeclaration::removeProperty(std::string_view property) {
  blink::CSSStyleDeclaration* style = GetStyle(element_, nullptr);
  if (!style) {
    return std::string();
  }
  blink::DummyExceptionStateForTesting exception_state;
  return ToStd(style->removeProperty(ToBlink(property), exception_state));
}

// Element -------------------------------------------------------------------

std::string Element::tagName() const {
  auto* e = GetAs<blink::Element>(*this);
  return e ? ToStd(e->tagName()) : std::string();
}

std::string Element::id() const {
  auto* e = GetAs<blink::Element>(*this);
  return e ? ToStd(e->GetIdAttribute()) : std::string();
}

std::string Element::getAttribute(std::string_view name) const {
  auto* e = GetAs<blink::Element>(*this);
  return e ? ToStd(e->getAttribute(ToAtomic(name))) : std::string();
}

bool Element::hasAttribute(std::string_view name) const {
  auto* e = GetAs<blink::Element>(*this);
  return e && e->hasAttribute(ToAtomic(name));
}

bool Element::setAttribute(std::string_view name, std::string_view value) {
  auto* e = GetAs<blink::Element>(*this);
  if (!e) {
    return false;
  }
  blink::DummyExceptionStateForTesting exception_state;
  e->setAttribute(ToAtomic(name), ToAtomic(value), exception_state);
  return !exception_state.HadException();
}

void Element::removeAttribute(std::string_view name) {
  if (auto* e = GetAs<blink::Element>(*this)) {
    e->removeAttribute(ToAtomic(name));
  }
}

CSSStyleDeclaration Element::style() const {
  CSSStyleDeclaration style;
  if (GetAs<blink::Element>(*this)) {
    style.element_ = ref_;
  }
  return style;
}

Element Element::querySelector(std::string_view selectors) const {
  auto* e = GetAs<blink::Element>(*this);
  if (!e) {
    return Element();
  }
  blink::DummyExceptionStateForTesting exception_state;
  blink::Element* result = e->QuerySelector(ToAtomic(selectors), exception_state);
  return Access::Wrap<Element>(exception_state.HadException() ? nullptr : result);
}

// Document ------------------------------------------------------------------

Element Document::getElementById(std::string_view id) const {
  auto* d = GetAs<blink::Document>(*this);
  return Access::Wrap<Element>(d ? d->getElementById(ToAtomic(id)) : nullptr);
}

Element Document::querySelector(std::string_view selectors) const {
  auto* d = GetAs<blink::Document>(*this);
  if (!d) {
    return Element();
  }
  blink::DummyExceptionStateForTesting exception_state;
  blink::Element* result = d->QuerySelector(ToAtomic(selectors), exception_state);
  return Access::Wrap<Element>(exception_state.HadException() ? nullptr : result);
}

Element Document::createElement(std::string_view localName) const {
  auto* d = GetAs<blink::Document>(*this);
  if (!d) {
    return Element();
  }
  blink::DummyExceptionStateForTesting exception_state;
  blink::Element* result =
      d->CreateElementForBinding(ToAtomic(localName), exception_state);
  return Access::Wrap<Element>(exception_state.HadException() ? nullptr : result);
}

Element Document::body() const {
  auto* d = GetAs<blink::Document>(*this);
  return Access::Wrap<Element>(d ? d->body() : nullptr);
}

std::string Document::title() const {
  auto* d = GetAs<blink::Document>(*this);
  return d ? ToStd(d->title()) : std::string();
}

void Document::setTitle(std::string_view title) {
  if (auto* d = GetAs<blink::Document>(*this)) {
    d->setTitle(ToBlink(title));
  }
}

// Entry point ----------------------------------------------------------------

void internal::RunMain(blink::WebLocalFrame* frame) {
  blink::WebDocument web_document = frame->GetDocument();
  // WebDocument converts to the engine's Document inside Blink (INSIDE_BLINK).
  blink::Document* document = web_document;
  if (!document) {
    return;
  }
  kenoMain(Access::Wrap<Document>(document));
}

}  // namespace keno
