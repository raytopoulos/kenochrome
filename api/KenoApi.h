// Copyright 2026 George Raftopoulos
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

// kenochrome's C++ API: the page's DOM, the way JavaScript sees it.
//
// Names follow the web API (getElementById, setAttribute, addEventListener...)
// so that MDN's documentation applies. This header includes nothing from
// Chromium: the classes are small handles to the engine's own objects.
//
// Prototype: written by hand in the shape the IDL generator will produce.
//
// Rules for now:
// - Use the API only on the page's main thread: inside kenoMain() and inside
//   event listeners.
// - A handle keeps its object alive. Don't keep handles in global or static
//   variables, and don't capture them in event listeners (that keeps them
//   alive forever): use event.currentTarget() instead.
// - Methods that throw a DOMException in JavaScript return false or an empty
//   handle here.

#ifndef KENOCHROME_API_KENOAPI_H_
#define KENOCHROME_API_KENOAPI_H_

#include <functional>
#include <memory>
#include <string>
#include <string_view>

namespace keno {

namespace internal {
struct TargetRef;
struct EventRef;
struct Access;
}  // namespace internal

class Event;
class EventTarget;
class Node;
class Element;
class Document;
class CSSStyleDeclaration;

using EventCallback = std::function<void(Event& event)>;

// https://developer.mozilla.org/docs/Web/API/Event
class Event {
 public:
  Event();
  ~Event();
  Event(const Event&);
  Event& operator=(const Event&);

  explicit operator bool() const;

  std::string type() const;
  EventTarget target() const;         // where the event happened
  EventTarget currentTarget() const;  // the object whose listener is running
  void preventDefault();
  void stopPropagation();

 private:
  friend struct internal::Access;
  std::shared_ptr<internal::EventRef> ref_;
};

// https://developer.mozilla.org/docs/Web/API/EventTarget
class EventTarget {
 public:
  EventTarget();
  ~EventTarget();
  EventTarget(const EventTarget&);
  EventTarget& operator=(const EventTarget&);

  // False for an empty handle, like null in JavaScript.
  explicit operator bool() const;
  bool operator==(const EventTarget& other) const;

  // The listener runs on the main thread each time the event fires. It stays
  // attached as long as the page lives (removeEventListener comes later).
  void addEventListener(std::string_view type,
                        EventCallback listener,
                        bool useCapture = false);

  // Checked downcast, like `instanceof`: an empty handle if this object is
  // not a T. T is Node, Element or Document.
  template <typename T>
  T as() const;

 protected:
  friend struct internal::Access;
  std::shared_ptr<internal::TargetRef> ref_;
};

// https://developer.mozilla.org/docs/Web/API/Node
class Node : public EventTarget {
 public:
  std::string nodeName() const;
  std::string textContent() const;
  void setTextContent(std::string_view text);
  Node parentNode() const;
  Document ownerDocument() const;
  // Returns the appended node, or an empty handle if the DOM refused it.
  Node appendChild(const Node& child);
};

// https://developer.mozilla.org/docs/Web/API/CSSStyleDeclaration
// The inline style of one element: element.style in JavaScript.
class CSSStyleDeclaration {
 public:
  CSSStyleDeclaration();
  ~CSSStyleDeclaration();
  CSSStyleDeclaration(const CSSStyleDeclaration&);
  CSSStyleDeclaration& operator=(const CSSStyleDeclaration&);

  std::string getPropertyValue(std::string_view property) const;
  // `priority` is "" or "important". Like JavaScript, unknown properties and
  // invalid values are ignored; returns false only if the engine refused the
  // change (a read-only declaration).
  bool setProperty(std::string_view property,
                   std::string_view value,
                   std::string_view priority = "");
  std::string removeProperty(std::string_view property);

 private:
  friend class Element;
  std::shared_ptr<internal::TargetRef> element_;
};

// https://developer.mozilla.org/docs/Web/API/Element
class Element : public Node {
 public:
  std::string tagName() const;
  std::string id() const;
  std::string getAttribute(std::string_view name) const;
  bool hasAttribute(std::string_view name) const;
  // Returns false for an invalid attribute name.
  bool setAttribute(std::string_view name, std::string_view value);
  void removeAttribute(std::string_view name);
  CSSStyleDeclaration style() const;
  Element querySelector(std::string_view selectors) const;
};

// https://developer.mozilla.org/docs/Web/API/Document
class Document : public Node {
 public:
  Element getElementById(std::string_view id) const;
  Element querySelector(std::string_view selectors) const;
  // Returns an empty handle for an invalid tag name.
  Element createElement(std::string_view localName) const;
  Element body() const;
  std::string title() const;
  void setTitle(std::string_view title);
};

template <>
Node EventTarget::as<Node>() const;
template <>
Element EventTarget::as<Element>() const;
template <>
Document EventTarget::as<Document>() const;

}  // namespace keno

// Your program's entry point, which you define. kenochrome calls it once the
// main frame's document is parsed (when JavaScript's DOMContentLoaded fires),
// for every page loaded in the main frame.
void kenoMain(keno::Document document);

#endif  // KENOCHROME_API_KENOAPI_H_
