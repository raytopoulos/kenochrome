// Copyright 2026 George Raftopoulos
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

// What the implementation files of KenoApi.h share: unwrapping handles to
// Blink objects, wrapping results, and converting strings. Private to api/.

#ifndef KENOCHROME_API_KENO_API_ACCESS_H_
#define KENOCHROME_API_KENO_API_ACCESS_H_

#include <cstdint>
#include <memory>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "kenochrome/api/KenoApi.h"
#include "third_party/blink/renderer/core/css/css_style_declaration.h"
#include "third_party/blink/renderer/core/dom/element.h"
#include "third_party/blink/renderer/core/dom/events/event.h"
#include "third_party/blink/renderer/core/dom/events/event_target.h"
#include "third_party/blink/renderer/core/dom/node.h"
#include "third_party/blink/renderer/core/execution_context/execution_context.h"
#include "third_party/blink/renderer/platform/bindings/exception_state.h"
#include "third_party/blink/renderer/platform/bindings/script_wrappable.h"
#include "third_party/blink/renderer/platform/heap/collection_support/heap_vector.h"
#include "third_party/blink/renderer/platform/heap/garbage_collected.h"
#include "third_party/blink/renderer/platform/heap/member.h"
#include "third_party/blink/renderer/platform/heap/persistent.h"
#include "third_party/blink/renderer/platform/wtf/casting.h"
#include "third_party/blink/renderer/platform/wtf/text/atomic_string.h"
#include "third_party/blink/renderer/platform/wtf/text/wtf_string.h"

namespace blink {
class DOMRectReadOnly;
class IntersectionObserverEntry;
class MutationRecord;
class ResizeObserverEntry;
class ScrollToOptions;
}  // namespace blink

namespace keno::internal {

class KenoEventListener;

// The frame whose code is running now: kenoMain()'s frame, or the frame of
// the function being called. What the program creates meanwhile belongs to it.
// Owners are only compared, never dereferenced, so they are kept as numbers.
using Owner = uintptr_t;

Owner CurrentOwner();

class ScopedOwner {
 public:
  explicit ScopedOwner(Owner owner);
  ScopedOwner(const ScopedOwner&) = delete;
  ScopedOwner& operator=(const ScopedOwner&) = delete;
  ~ScopedOwner();

 private:
  Owner previous_;
};

// A Persistent is a root for Blink's garbage collector: while a handle
// exists, the object it points to is not collected.
struct TargetRef {
  explicit TargetRef(blink::EventTarget* t);
  ~TargetRef();
  blink::Persistent<blink::EventTarget> target;
};

struct EventRef {
  explicit EventRef(blink::Event* e);
  ~EventRef();
  blink::Persistent<blink::Event> event;
};

struct StyleRef {
  StyleRef(blink::CSSStyleDeclaration* s, blink::ExecutionContext* c);
  ~StyleRef();
  blink::Persistent<blink::CSSStyleDeclaration> style;
  blink::Persistent<blink::ExecutionContext> context;
};

// For ObjectHandle. The handle's class says which Blink class this is.
struct ObjectRef {
  explicit ObjectRef(blink::ScriptWrappable* o);
  ~ObjectRef();
  blink::Persistent<blink::ScriptWrappable> object;
};

struct Access {
  template <typename T>
  static T WrapObject(blink::ScriptWrappable* object) {
    T handle;
    if (object) {
      static_cast<ObjectHandle&>(handle).ref_ =
          std::make_shared<ObjectRef>(object);
    }
    return handle;
  }

  // BlinkT must be the class that the handle's class always wraps.
  template <typename BlinkT = blink::ScriptWrappable>
  static BlinkT* GetObject(const ObjectHandle& handle) {
    const auto& ref = handle.ref_;
    return ref ? static_cast<BlinkT*>(ref->object.Get()) : nullptr;
  }

  template <typename T>
  static T Wrap(blink::EventTarget* target) {
    T handle;
    if (target) {
      static_cast<EventTarget&>(handle).ref_ =
          std::make_shared<TargetRef>(target);
    }
    return handle;
  }

  template <typename T = Event>
  static T WrapEvent(blink::Event* event) {
    T handle;
    if (event) {
      static_cast<Event&>(handle).ref_ = std::make_shared<EventRef>(event);
    }
    return handle;
  }

  static CSSStyleDeclaration WrapStyle(blink::CSSStyleDeclaration* style,
                                       blink::ExecutionContext* context) {
    CSSStyleDeclaration handle;
    if (style) {
      handle.ref_ = std::make_shared<StyleRef>(style, context);
    }
    return handle;
  }

  static EventListener WrapListener(KenoEventListener* listener);

  // A handle that shares an existing reference (observers).
  template <typename T, typename Ref>
  static T FromRef(std::shared_ptr<Ref> ref) {
    T handle;
    handle.ref_ = std::move(ref);
    return handle;
  }

  // For dll/: the reference inside a handle, and a handle of class T around a
  // reference.
  static const std::shared_ptr<TargetRef>& RefOf(const EventTarget& handle) {
    return handle.ref_;
  }
  static const std::shared_ptr<EventRef>& RefOf(const Event& handle) {
    return handle.ref_;
  }
  static const std::shared_ptr<ObjectRef>& RefOf(const ObjectHandle& handle) {
    return handle.ref_;
  }
  static const std::shared_ptr<StyleRef>& RefOf(
      const CSSStyleDeclaration& handle) {
    return handle.ref_;
  }
  template <typename T>
  static T WithRef(const std::shared_ptr<TargetRef>& ref) {
    T handle;
    static_cast<EventTarget&>(handle).ref_ = ref;
    return handle;
  }
  template <typename T>
  static T WithRef(const std::shared_ptr<EventRef>& ref) {
    T handle;
    static_cast<Event&>(handle).ref_ = ref;
    return handle;
  }
  template <typename T>
  static T WithRef(const std::shared_ptr<ObjectRef>& ref) {
    T handle;
    static_cast<ObjectHandle&>(handle).ref_ = ref;
    return handle;
  }
  template <typename T>
  static T WithRef(const std::shared_ptr<StyleRef>& ref) {
    T handle;
    handle.ref_ = ref;
    return handle;
  }

  static blink::EventTarget* Get(const EventTarget& handle) {
    const auto& ref = handle.ref_;
    return ref ? ref->target.Get() : nullptr;
  }

  static blink::Event* Get(const Event& handle) {
    return handle.ref_ ? handle.ref_->event.Get() : nullptr;
  }

  static blink::CSSStyleDeclaration* Get(const CSSStyleDeclaration& handle) {
    return handle.ref_ ? handle.ref_->style.Get() : nullptr;
  }

  static blink::ExecutionContext* ContextOf(const CSSStyleDeclaration& handle) {
    return handle.ref_ ? handle.ref_->context.Get() : nullptr;
  }

  static KenoEventListener* Get(const EventListener& handle);

  static ScriptContext ToScript(blink::Element* element, std::string path) {
    ScriptContext script;
    script.element_ = Wrap<Element>(element);
    script.path_ = std::move(path);
    return script;
  }

  static bool IsText(const NodeOrString& item) { return item.is_text_; }
  static const std::string& TextOf(const NodeOrString& item) {
    return item.text_;
  }
  static const Node& NodeOf(const NodeOrString& item) { return item.node_; }

  // Observer records; see keno_observers.cc.
  static MutationRecord ToRecord(blink::MutationRecord& record);
  static ResizeObserverEntry ToEntry(const blink::ResizeObserverEntry& entry);
  static IntersectionObserverEntry ToEntry(
      const blink::IntersectionObserverEntry& entry);
};

inline blink::String ToBlink(std::string_view s) {
  return blink::String::FromUtf8(s);
}

inline blink::AtomicString ToAtomic(std::string_view s) {
  return blink::AtomicString(ToBlink(s));
}

inline std::string ToStd(const blink::String& s) {
  return s.Utf8();
}

inline std::string ToStd(const blink::AtomicString& s) {
  return s.GetString().Utf8();
}

inline blink::Node* GetNode(const EventTarget& handle) {
  blink::EventTarget* target = Access::Get(handle);
  return target ? target->ToNode() : nullptr;
}

template <typename T>
T* GetAs(const EventTarget& handle) {
  return blink::DynamicTo<T>(GetNode(handle));
}

DOMRect ToRect(const blink::DOMRectReadOnly& rect);

// The text of a <script> element, or its file's; see keno_scripts.cc.
std::string ReadScript(const Element& element);

// Null for an unknown scroll behavior.
blink::ScrollToOptions* ToBlink(const ScrollToOptions& options);

}  // namespace keno::internal

#endif  // KENOCHROME_API_KENO_API_ACCESS_H_
