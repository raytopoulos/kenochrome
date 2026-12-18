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
// How JavaScript maps to C++ here:
// - Classes and inheritance follow the WebIDL: Element and Document both
//   derive from Node. Members that the IDL shares through mixins (ParentNode,
//   ChildNode...) come from small class templates, so they exist exactly on
//   the classes that have them in JavaScript.
// - Properties are methods: `el.id` is el.id(), `el.id = x` is el.setId(x).
// - null is an empty handle; test it with `if (handle)`.
// - A handle is like a pointer: copies refer to the same object, and methods
//   that change the object work on const handles too (like a JavaScript
//   `const el`), so handles captured in lambdas can be used directly.
// - Lists (querySelectorAll, children, childNodes...) return a std::vector
//   snapshot. JavaScript's live collections are read at the time of the call.
// - Methods that throw a DOMException in JavaScript return false or an empty
//   handle here.
// - Option dictionaries are structs, so designated initializers work:
//   el.addEventListener("click", f, {.once = true}).
//
// Rules for now:
// - Use the API only on the page's main thread: inside kenoMain() and inside
//   event listeners.
// - Don't keep handles in global or static variables. Handles captured in
//   event listeners are fine: kenochrome releases all listeners when the page
//   goes away.

#ifndef KENOCHROME_API_KENOAPI_H_
#define KENOCHROME_API_KENOAPI_H_

#include <any>
#include <cstdint>
#include <functional>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace keno {

namespace internal {
struct TargetRef;
struct EventRef;
struct ListenerRef;
struct Access;
}  // namespace internal

class Event;
class EventTarget;
class Node;
class CharacterData;
class Text;
class Element;
class DocumentFragment;
class Document;
class CSSStyleDeclaration;
class DOMTokenList;
class DOMStringMap;

using EventCallback = std::function<void(Event& event)>;

// Events --------------------------------------------------------------------

// https://developer.mozilla.org/docs/Web/API/Event/Event#options
struct EventInit {
  bool bubbles = false;
  bool cancelable = false;
  bool composed = false;
};

// https://developer.mozilla.org/docs/Web/API/Event
class Event {
 public:
  // An empty handle.
  Event();
  // A new event, to fire with dispatchEvent(): new Event(type, init).
  explicit Event(std::string_view type, const EventInit& init = {});
  ~Event();
  Event(const Event&);
  Event& operator=(const Event&);

  explicit operator bool() const;

  std::string type() const;
  EventTarget target() const;         // where the event happened
  EventTarget currentTarget() const;  // the object whose listener is running
  bool bubbles() const;
  bool cancelable() const;
  bool defaultPrevented() const;
  // 0 none, 1 capturing, 2 at target, 3 bubbling (Event.eventPhase).
  int eventPhase() const;
  bool isTrusted() const;  // true if the engine fired it, not the page
  void preventDefault() const;
  void stopPropagation() const;
  void stopImmediatePropagation() const;

  // Checked downcast, like `instanceof`: an empty handle if this event is not
  // a T. T is MouseEvent, KeyboardEvent, InputEvent or CustomEvent.
  template <typename T>
  T as() const;

 protected:
  friend struct internal::Access;
  std::shared_ptr<internal::EventRef> ref_;
};

// https://developer.mozilla.org/docs/Web/API/CustomEvent/CustomEvent#options
struct CustomEventInit {
  bool bubbles = false;
  bool cancelable = false;
  bool composed = false;
  std::any detail;  // any C++ value; JavaScript's detail
};

// https://developer.mozilla.org/docs/Web/API/CustomEvent
// An event fired by the program itself, carrying any C++ value.
class CustomEvent : public Event {
 public:
  CustomEvent() = default;
  explicit CustomEvent(std::string_view type, CustomEventInit init = {});
  // The value given at creation; empty if none. Use std::any_cast to read it.
  std::any detail() const;
};

// https://developer.mozilla.org/docs/Web/API/MouseEvent
// Also the base of pointer, wheel and drag events.
class MouseEvent : public Event {
 public:
  double clientX() const;  // relative to the viewport
  double clientY() const;
  double offsetX() const;  // relative to the target element's padding edge
  double offsetY() const;
  double pageX() const;  // relative to the whole document
  double pageY() const;
  double screenX() const;
  double screenY() const;
  // The button that changed: 0 main, 1 middle, 2 secondary, 3 back, 4 forward.
  int button() const;
  // Buttons held down, as bits: 1 main, 2 secondary, 4 middle.
  unsigned buttons() const;
  int detail() const;  // click count for click and dblclick
  bool ctrlKey() const;
  bool shiftKey() const;
  bool altKey() const;
  bool metaKey() const;
};

// https://developer.mozilla.org/docs/Web/API/KeyboardEvent
class KeyboardEvent : public Event {
 public:
  std::string key() const;   // the character or key name: "a", "Enter"...
  std::string code() const;  // the physical key: "KeyA", "Enter"...
  bool repeat() const;       // held down and auto-repeating
  bool isComposing() const;  // during IME composition
  bool ctrlKey() const;
  bool shiftKey() const;
  bool altKey() const;
  bool metaKey() const;
};

// https://developer.mozilla.org/docs/Web/API/InputEvent
class InputEvent : public Event {
 public:
  std::string data() const;       // inserted text, if any
  std::string inputType() const;  // "insertText", "deleteContentBackward"...
  bool isComposing() const;
};

template <>
CustomEvent Event::as<CustomEvent>() const;
template <>
MouseEvent Event::as<MouseEvent>() const;
template <>
KeyboardEvent Event::as<KeyboardEvent>() const;
template <>
InputEvent Event::as<InputEvent>() const;

// https://developer.mozilla.org/docs/Web/API/EventTarget/addEventListener#options
struct AddEventListenerOptions {
  bool capture = false;
  bool once = false;  // remove the listener after its first call
  // true: the listener promises not to call preventDefault(), so scrolling
  // never waits for it. Unset: the engine's default.
  std::optional<bool> passive;
};

// https://developer.mozilla.org/docs/Web/API/EventTarget/removeEventListener#options
struct EventListenerOptions {
  bool capture = false;
};

// A listener added with addEventListener(). In JavaScript you remove a
// listener by passing the same function again; here you pass this handle.
class EventListener {
 public:
  EventListener();
  ~EventListener();
  EventListener(const EventListener&);
  EventListener& operator=(const EventListener&);
  explicit operator bool() const;

 private:
  friend struct internal::Access;
  std::shared_ptr<internal::ListenerRef> ref_;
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

  // The listener runs on the main thread each time the event fires.
  EventListener addEventListener(std::string_view type,
                                 EventCallback listener,
                                 bool useCapture = false) const;
  EventListener addEventListener(std::string_view type,
                                 EventCallback listener,
                                 const AddEventListenerOptions& options) const;
  // `useCapture` must match the value the listener was added with.
  void removeEventListener(std::string_view type,
                           const EventListener& listener,
                           bool useCapture = false) const;
  void removeEventListener(std::string_view type,
                           const EventListener& listener,
                           const EventListenerOptions& options) const;
  // Fires the event at this object. Returns false if a listener called
  // preventDefault() on a cancelable event, or if the event can't be fired
  // (empty, or already being dispatched).
  bool dispatchEvent(const Event& event) const;

  // Checked downcast, like `instanceof`: an empty handle if this object is
  // not a T. T is Node, CharacterData, Text, Element, DocumentFragment or
  // Document.
  template <typename T>
  T as() const;

 protected:
  friend struct internal::Access;
  std::shared_ptr<internal::TargetRef> ref_;
};

// Nodes ---------------------------------------------------------------------

// https://developer.mozilla.org/docs/Web/API/Node
class Node : public EventTarget {
 public:
  // Node.nodeType values.
  static constexpr unsigned short ELEMENT_NODE = 1;
  static constexpr unsigned short ATTRIBUTE_NODE = 2;
  static constexpr unsigned short TEXT_NODE = 3;
  static constexpr unsigned short CDATA_SECTION_NODE = 4;
  static constexpr unsigned short PROCESSING_INSTRUCTION_NODE = 7;
  static constexpr unsigned short COMMENT_NODE = 8;
  static constexpr unsigned short DOCUMENT_NODE = 9;
  static constexpr unsigned short DOCUMENT_TYPE_NODE = 10;
  static constexpr unsigned short DOCUMENT_FRAGMENT_NODE = 11;

  unsigned short nodeType() const;
  std::string nodeName() const;
  std::string textContent() const;
  void setTextContent(std::string_view text) const;

  Node parentNode() const;
  Element parentElement() const;
  Document ownerDocument() const;
  std::vector<Node> childNodes() const;
  Node firstChild() const;
  Node lastChild() const;
  Node previousSibling() const;
  Node nextSibling() const;
  bool hasChildNodes() const;
  bool isConnected() const;  // whether the node is in a document
  // Whether `other` is this node or one of its descendants.
  bool contains(const Node& other) const;

  // These return the node they were given, or an empty handle if the DOM
  // refused the change.
  Node appendChild(const Node& child) const;
  Node insertBefore(const Node& node, const Node& child) const;  // empty child: append
  Node removeChild(const Node& child) const;
  Node replaceChild(const Node& node, const Node& child) const;
  Node cloneNode(bool deep = false) const;
};

// A node or a string, as JavaScript's append(), before() and similar methods
// accept. Strings become text nodes.
class NodeOrString {
 public:
  NodeOrString(const Node& node);          // NOLINT: implicit
  NodeOrString(std::string_view text);     // NOLINT: implicit
  NodeOrString(const char* text);          // NOLINT: implicit
  NodeOrString(const std::string& text);   // NOLINT: implicit
  ~NodeOrString();
  NodeOrString(const NodeOrString&);
  NodeOrString& operator=(const NodeOrString&);

 private:
  friend struct internal::Access;
  Node node_;
  std::string text_;
  bool is_text_ = false;
};

// https://developer.mozilla.org/docs/Web/API/Element#instance_methods
// (ParentNode): Element, Document and DocumentFragment.
template <typename Self>
class ParentNode {
 public:
  std::vector<Element> children() const;
  Element firstElementChild() const;
  Element lastElementChild() const;
  unsigned childElementCount() const;

  // An empty handle or list if nothing matches or the selector is invalid.
  Element querySelector(std::string_view selectors) const;
  std::vector<Element> querySelectorAll(std::string_view selectors) const;

  // Each takes any number of nodes and strings. Return false if the DOM
  // refused the change.
  template <typename... Items>
  bool append(const Items&... items) const {
    return appendItems({NodeOrString(items)...});
  }
  template <typename... Items>
  bool prepend(const Items&... items) const {
    return prependItems({NodeOrString(items)...});
  }
  template <typename... Items>
  bool replaceChildren(const Items&... items) const {
    return replaceChildrenItems({NodeOrString(items)...});
  }

  bool appendItems(const std::vector<NodeOrString>& items) const;
  bool prependItems(const std::vector<NodeOrString>& items) const;
  bool replaceChildrenItems(const std::vector<NodeOrString>& items) const;
};

// (ChildNode): Element and CharacterData (Text, Comment).
template <typename Self>
class ChildNode {
 public:
  template <typename... Items>
  bool before(const Items&... items) const {
    return beforeItems({NodeOrString(items)...});
  }
  template <typename... Items>
  bool after(const Items&... items) const {
    return afterItems({NodeOrString(items)...});
  }
  template <typename... Items>
  bool replaceWith(const Items&... items) const {
    return replaceWithItems({NodeOrString(items)...});
  }
  // Removes this node from its parent.
  void remove() const;

  bool beforeItems(const std::vector<NodeOrString>& items) const;
  bool afterItems(const std::vector<NodeOrString>& items) const;
  bool replaceWithItems(const std::vector<NodeOrString>& items) const;
};

// (NonDocumentTypeChildNode): Element and CharacterData.
template <typename Self>
class NonDocumentTypeChildNode {
 public:
  Element previousElementSibling() const;
  Element nextElementSibling() const;
};

// (NonElementParentNode): Document and DocumentFragment.
template <typename Self>
class NonElementParentNode {
 public:
  Element getElementById(std::string_view id) const;
};

// https://developer.mozilla.org/docs/Web/API/CharacterData
class CharacterData : public Node,
                      public ChildNode<CharacterData>,
                      public NonDocumentTypeChildNode<CharacterData> {
 public:
  CharacterData();
  ~CharacterData();
  CharacterData(const CharacterData&);
  CharacterData& operator=(const CharacterData&);

  std::string data() const;
  void setData(std::string_view data) const;
  unsigned length() const;  // in UTF-16 code units, like JavaScript
};

// https://developer.mozilla.org/docs/Web/API/Text
class Text : public CharacterData {};

// Helpers of Element ---------------------------------------------------------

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
                   std::string_view priority = "") const;
  std::string removeProperty(std::string_view property) const;

 private:
  friend class Element;
  std::shared_ptr<internal::TargetRef> element_;
};

// https://developer.mozilla.org/docs/Web/API/DOMTokenList
// element.classList: the element's classes as a set.
class DOMTokenList {
 public:
  DOMTokenList();
  ~DOMTokenList();
  DOMTokenList(const DOMTokenList&);
  DOMTokenList& operator=(const DOMTokenList&);

  unsigned length() const;
  std::string item(unsigned index) const;  // "" past the end
  bool contains(std::string_view token) const;
  // add() and remove() take any number of tokens. They return false for an
  // empty token or one with spaces (JavaScript throws).
  template <typename... Tokens>
  bool add(const Tokens&... tokens) const {
    return addTokens({std::string_view(tokens)...});
  }
  template <typename... Tokens>
  bool remove(const Tokens&... tokens) const {
    return removeTokens({std::string_view(tokens)...});
  }
  // Adds the token if missing, removes it if present; with `force`, only
  // adds (true) or only removes (false). Returns whether it is now present.
  bool toggle(std::string_view token, std::optional<bool> force = std::nullopt) const;
  // Returns false if `token` wasn't present.
  bool replace(std::string_view token, std::string_view newToken) const;
  std::string value() const;  // all tokens as one string
  void setValue(std::string_view value) const;

  bool addTokens(const std::vector<std::string_view>& tokens) const;
  bool removeTokens(const std::vector<std::string_view>& tokens) const;

 private:
  friend class Element;
  std::shared_ptr<internal::TargetRef> element_;
};

// https://developer.mozilla.org/docs/Web/API/HTMLElement/dataset
// element.dataset: the data-* attributes. Names are in camelCase, as in
// JavaScript: get("userId") reads data-user-id.
class DOMStringMap {
 public:
  DOMStringMap();
  ~DOMStringMap();
  DOMStringMap(const DOMStringMap&);
  DOMStringMap& operator=(const DOMStringMap&);

  bool has(std::string_view name) const;
  std::string get(std::string_view name) const;  // "" if missing
  // Returns false for a name JavaScript rejects (e.g. "-a").
  bool set(std::string_view name, std::string_view value) const;
  void remove(std::string_view name) const;  // JavaScript: delete dataset.name
  std::vector<std::string> keys() const;

 private:
  friend class Element;
  std::shared_ptr<internal::TargetRef> element_;
};

// Element, DocumentFragment, Document ----------------------------------------

// https://developer.mozilla.org/docs/Web/API/Element
class Element : public Node,
                public ParentNode<Element>,
                public ChildNode<Element>,
                public NonDocumentTypeChildNode<Element> {
 public:
  Element();
  ~Element();
  Element(const Element&);
  Element& operator=(const Element&);

  std::string tagName() const;
  std::string id() const;
  void setId(std::string_view id) const;
  std::string className() const;
  void setClassName(std::string_view className) const;
  DOMTokenList classList() const;
  DOMStringMap dataset() const;
  // JavaScript has style on HTMLElement and SVGElement; here every element.
  CSSStyleDeclaration style() const;

  std::string getAttribute(std::string_view name) const;  // "" if missing
  bool hasAttribute(std::string_view name) const;
  std::vector<std::string> getAttributeNames() const;
  // Returns false for an invalid attribute name.
  bool setAttribute(std::string_view name, std::string_view value) const;
  void removeAttribute(std::string_view name) const;
  // Returns whether the attribute is now present.
  bool toggleAttribute(std::string_view name,
                       std::optional<bool> force = std::nullopt) const;

  // Whether this element matches a CSS selector (false for an invalid one).
  bool matches(std::string_view selectors) const;
  // The nearest ancestor-or-self that matches a CSS selector.
  Element closest(std::string_view selectors) const;

  std::string innerHTML() const;
  // Parses `html` and replaces the content with it. Returns false if the
  // engine refused it.
  bool setInnerHTML(std::string_view html) const;
  std::string outerHTML() const;
};

// https://developer.mozilla.org/docs/Web/API/DocumentFragment
// Nodes that aren't in the page yet; appending a fragment moves its children.
class DocumentFragment : public Node,
                         public ParentNode<DocumentFragment>,
                         public NonElementParentNode<DocumentFragment> {
 public:
  DocumentFragment();
  ~DocumentFragment();
  DocumentFragment(const DocumentFragment&);
  DocumentFragment& operator=(const DocumentFragment&);
};

// https://developer.mozilla.org/docs/Web/API/Document
class Document : public Node,
                 public ParentNode<Document>,
                 public NonElementParentNode<Document> {
 public:
  Document();
  ~Document();
  Document(const Document&);
  Document& operator=(const Document&);

  // Returns an empty handle for an invalid tag name.
  Element createElement(std::string_view localName) const;
  Text createTextNode(std::string_view data) const;
  DocumentFragment createDocumentFragment() const;

  Element documentElement() const;  // <html>
  Element head() const;
  Element body() const;
  std::string title() const;
  void setTitle(std::string_view title) const;
};

template <>
Node EventTarget::as<Node>() const;
template <>
CharacterData EventTarget::as<CharacterData>() const;
template <>
Text EventTarget::as<Text>() const;
template <>
Element EventTarget::as<Element>() const;
template <>
DocumentFragment EventTarget::as<DocumentFragment>() const;
template <>
Document EventTarget::as<Document>() const;

}  // namespace keno

// Your program's entry point, which you define. kenochrome calls it once the
// main frame's document is parsed (when JavaScript's DOMContentLoaded fires),
// for every page loaded in the main frame.
void kenoMain(keno::Document document);

#endif  // KENOCHROME_API_KENOAPI_H_
