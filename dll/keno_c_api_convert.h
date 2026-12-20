// Copyright 2026 George Raftopoulos
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

// The DLL's side of the C interface: turns what keno_c_api.h passes around
// into KenoApi.h's classes (In) and back (Out). Private to dll/.

#ifndef KENOCHROME_DLL_KENO_C_API_CONVERT_H_
#define KENOCHROME_DLL_KENO_C_API_CONVERT_H_

#include <cstddef>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "base/compiler_specific.h"
#include "base/containers/span.h"
#include "kenochrome/api/KenoApi.h"
#include "kenochrome/api/keno_api_access.h"
#include "kenochrome/dll/keno_c_api.h"

// A C handle is a reference like the ones inside KenoApi.h's handles.
struct KenoTarget {
  std::shared_ptr<keno::internal::TargetRef> ref;
};
struct KenoEvent {
  std::shared_ptr<keno::internal::EventRef> ref;
};
struct KenoObject {
  std::shared_ptr<keno::internal::ObjectRef> ref;
};
struct KenoStyle {
  std::shared_ptr<keno::internal::StyleRef> ref;
};

namespace keno::internal {

// Numbers, texts and rectangles ------------------------------------------------

inline std::string_view In(KenoStr text) {
  return text.data ? std::string_view(text.data, text.size)
                   : std::string_view("");
}
inline std::optional<bool> In(const bool* value) {
  return value ? std::optional<bool>(*value) : std::nullopt;
}
inline std::optional<double> In(const double* value) {
  return value ? std::optional<double>(*value) : std::nullopt;
}

inline KenoStr ToC(std::string_view text) {
  return {text.data(), text.size()};
}

inline KenoRect Out(const DOMRect& rect) {
  return {rect.x(), rect.y(), rect.width(), rect.height()};
}

inline void Out(const std::string& text, KenoStrSink sink) {
  sink.add(sink.context, ToC(text));
}

template <typename T>
bool Out(const std::optional<T>& value, T* result) {
  if (value) {
    *result = *value;
  }
  return value.has_value();
}

// Handles ----------------------------------------------------------------------

// T is the handle's class. C handles don't know it: like KenoApi.h's own
// handles, the methods do nothing on an object of another class.
template <typename T>
T In(const KenoTarget* target) {
  return target ? Access::WithRef<T>(target->ref) : T();
}
template <typename T>
T In(const KenoEvent* event) {
  return event ? Access::WithRef<T>(event->ref) : T();
}
template <typename T>
T In(const KenoObject* object) {
  return object ? Access::WithRef<T>(object->ref) : T();
}
template <typename T>
T In(const KenoStyle* style) {
  return style ? Access::WithRef<T>(style->ref) : T();
}

template <typename CHandle, typename Ref>
CHandle* NewHandle(const std::shared_ptr<Ref>& ref) {
  return ref ? new CHandle{ref} : nullptr;
}

inline KenoTarget* Out(const EventTarget& handle) {
  return NewHandle<KenoTarget>(Access::RefOf(handle));
}
inline KenoEvent* Out(const Event& handle) {
  return NewHandle<KenoEvent>(Access::RefOf(handle));
}
inline KenoObject* Out(const ObjectHandle& handle) {
  return NewHandle<KenoObject>(Access::RefOf(handle));
}
inline KenoStyle* Out(const CSSStyleDeclaration& handle) {
  return NewHandle<KenoStyle>(Access::RefOf(handle));
}

// Lends a handle to one of the program's functions, without allocating.
class Lent {
 public:
  explicit Lent(const EventTarget& handle) : target_{Access::RefOf(handle)} {}
  const KenoTarget* get() const { return target_.ref ? &target_ : nullptr; }

 private:
  KenoTarget target_;
};

// Lists --------------------------------------------------------------------------

template <typename T>
T InItem(const KenoStr& text) {
  return T(In(text));
}
template <typename T>
T InItem(const double& value) {
  return value;
}
template <typename T>
T InItem(const KenoTarget* const& target) {
  return In<T>(target);
}
template <typename T>
T InItem(const KenoObject* const& object) {
  return In<T>(object);
}
template <typename T>
T InItem(const KenoNodeOrString& item) {
  return item.isText ? T(In(item.text)) : T(In<Node>(item.node));
}

template <typename T, typename Item>
std::vector<T> InList(const Item* items, size_t count) {
  std::vector<T> result;
  if (items) {
    // SAFETY: part of the C interface's contract.
    for (const Item& item : UNSAFE_BUFFERS(base::span(items, count))) {
      result.push_back(InItem<T>(item));
    }
  }
  return result;
}

inline void Out(const std::vector<std::string>& texts, KenoStrSink sink) {
  for (const std::string& text : texts) {
    Out(text, sink);
  }
}

inline void Out(const std::vector<DOMRect>& rects, KenoRectSink sink) {
  for (const DOMRect& rect : rects) {
    sink.add(sink.context, Out(rect));
  }
}

template <typename T>
void Out(const std::vector<T>& handles, KenoTargetSink sink) {
  for (const T& handle : handles) {
    sink.add(sink.context, Lent(handle).get());
  }
}

template <typename T>
void Out(const std::vector<T>& handles, KenoObjectSink sink) {
  for (const T& handle : handles) {
    KenoObject object{Access::RefOf(handle)};
    sink.add(sink.context, object.ref ? &object : nullptr);
  }
}

// Options: generated, in keno_c_api_dom.cc ----------------------------------------

EventInit In(const KenoEventInit& c);
AddEventListenerOptions In(const KenoAddEventListenerOptions& c);
FocusOptions In(const KenoFocusOptions& c);
ScrollToOptions In(const KenoScrollToOptions& c);
ScrollIntoViewOptions In(const KenoScrollIntoViewOptions& c);
CSSStyleSheetInit In(const KenoCSSStyleSheetInit& c);
KeyframeAnimationOptions In(const KenoKeyframeAnimationOptions& c);
ShadowRootInit In(const KenoShadowRootInit& c);
MutationObserverInit In(const KenoMutationObserverInit& c);
ResizeObserverOptions In(const KenoResizeObserverOptions& c);
IntersectionObserverInit In(const KenoIntersectionObserverInit& c);

}  // namespace keno::internal

#endif  // KENOCHROME_DLL_KENO_C_API_CONVERT_H_
