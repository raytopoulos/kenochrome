// Copyright 2026 George Raftopoulos
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

// kenochrome's C++ API: the page's DOM, the way JavaScript sees it.
//
// Names follow the web API (getElementById, setAttribute, addEventListener...)
// so that MDN's documentation applies. This header includes nothing from
// Chromium: the classes are small handles to the engine's own objects.
//
// Programs use it in one of two ways, with the same code:
// - With kenochrome.dll: any C++20 compiler, such as a Visual Studio project.
//   Include this header and link kenochrome.dll.lib; see "Using the DLL" in
//   README.md. The classes are then inline code over the DLL's C functions
//   (dll/keno_client.h, included at the end of this file).
// - Built together with the engine, by Chromium's build: see keno_program in
//   BUILD.gn, which defines KENO_WITH_ENGINE.
//
// Prototype: written by hand in the shape the IDL generator will produce. After
// changing it, run tools/gen_c_api.py, which updates the DLL's C functions.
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
//   the functions you give to the API (listeners, timers, observers...). To
//   reach the page from another thread, use a Channel.
// - Don't keep handles in global or static variables. Handles captured in the
//   functions you give to the API are fine: kenochrome releases all of them
//   when the page goes away.

#ifndef KENOCHROME_API_KENOAPI_H_
#define KENOCHROME_API_KENOAPI_H_

#include <any>
#include <cstdint>
#include <functional>
#include <initializer_list>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace keno {

namespace internal {
struct TargetRef;
struct EventRef;
struct ListenerRef;
struct StyleRef;
struct ObjectRef;
struct MutationObserverRef;
struct ResizeObserverRef;
struct IntersectionObserverRef;
struct ChannelRef;
struct Access;
}  // namespace internal

class Event;
class EventTarget;
class Node;
class CharacterData;
class Text;
class Element;
class DocumentFragment;
class ShadowRoot;
class HTMLSlotElement;
class Document;
class Animation;
class Selection;
class Range;
class DataTransfer;
class CSSStyleSheet;
class HTMLFormElement;
class HTMLOptionElement;
class Window;
class MediaQueryList;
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
  // a T. T is any event class below: MouseEvent, KeyboardEvent, CustomEvent...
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
  // mouseover, mouseout...: the element the pointer came from or went to.
  EventTarget relatedTarget() const;
};

// https://developer.mozilla.org/docs/Web/API/PointerEvent
// Mouse, pen and touch input: pointerdown, pointermove, pointerup, click...
class PointerEvent : public MouseEvent {
 public:
  int pointerId() const;
  std::string pointerType() const;  // "mouse", "pen" or "touch"
  bool isPrimary() const;
  double pressure() const;  // 0 to 1
  double width() const;     // contact size
  double height() const;
  int tiltX() const;  // pen tilt, in degrees
  int tiltY() const;
  int twist() const;
};

// https://developer.mozilla.org/docs/Web/API/WheelEvent
class WheelEvent : public MouseEvent {
 public:
  double deltaX() const;
  double deltaY() const;
  double deltaZ() const;
  unsigned deltaMode() const;  // unit of the deltas: 0 pixels, 1 lines, 2 pages
};

// https://developer.mozilla.org/docs/Web/API/FocusEvent
// focus, blur, focusin, focusout.
class FocusEvent : public Event {
 public:
  EventTarget relatedTarget() const;  // the other element, losing or gaining focus
};

// https://developer.mozilla.org/docs/Web/API/SubmitEvent
// A form's submit event. Call preventDefault() to handle the form yourself;
// otherwise the engine navigates to the form's action.
class SubmitEvent : public Event {
 public:
  Element submitter() const;  // the button used, if any
};

// https://developer.mozilla.org/docs/Web/API/MediaQueryListEvent
// The change event of a MediaQueryList.
class MediaQueryListEvent : public Event {
 public:
  bool matches() const;
  std::string media() const;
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

// https://developer.mozilla.org/docs/Web/API/DragEvent
// dragstart, dragenter, dragover, dragleave, drop, dragend. An element accepts
// drops if its dragover listener calls preventDefault().
class DragEvent : public MouseEvent {
 public:
  DataTransfer dataTransfer() const;
};

// https://developer.mozilla.org/docs/Web/API/ClipboardEvent
// copy, cut and paste. To put your own data on the clipboard, listen for copy,
// call clipboardData().setData() and then preventDefault().
class ClipboardEvent : public Event {
 public:
  DataTransfer clipboardData() const;
};

// https://developer.mozilla.org/docs/Web/API/ToggleEvent
// beforetoggle and toggle, of popovers and dialogs.
class ToggleEvent : public Event {
 public:
  std::string oldState() const;  // "open" or "closed"
  std::string newState() const;
};

// https://developer.mozilla.org/docs/Web/API/AnimationEvent
// animationstart, animationend...: animations that come from CSS.
class AnimationEvent : public Event {
 public:
  std::string animationName() const;  // the @keyframes name
  double elapsedTime() const;         // in seconds
  std::string pseudoElement() const;  // "::before"..., or ""
};

// https://developer.mozilla.org/docs/Web/API/TransitionEvent
// transitionstart, transitionend...
class TransitionEvent : public Event {
 public:
  std::string propertyName() const;
  double elapsedTime() const;  // in seconds
  std::string pseudoElement() const;
};

template <>
CustomEvent Event::as<CustomEvent>() const;
template <>
MouseEvent Event::as<MouseEvent>() const;
template <>
KeyboardEvent Event::as<KeyboardEvent>() const;
template <>
InputEvent Event::as<InputEvent>() const;
template <>
PointerEvent Event::as<PointerEvent>() const;
template <>
WheelEvent Event::as<WheelEvent>() const;
template <>
FocusEvent Event::as<FocusEvent>() const;
template <>
SubmitEvent Event::as<SubmitEvent>() const;
template <>
MediaQueryListEvent Event::as<MediaQueryListEvent>() const;
template <>
DragEvent Event::as<DragEvent>() const;
template <>
ClipboardEvent Event::as<ClipboardEvent>() const;
template <>
ToggleEvent Event::as<ToggleEvent>() const;
template <>
AnimationEvent Event::as<AnimationEvent>() const;
template <>
TransitionEvent Event::as<TransitionEvent>() const;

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
  // not a T. T is Node or any class below that derives from it, Window,
  // MediaQueryList or Animation: el.as<HTMLInputElement>().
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
// A set of CSS properties: an element's inline style (element.style()) or its
// computed style (getComputedStyle(element)), which is read-only.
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
  std::string getPropertyPriority(std::string_view property) const;
  unsigned length() const;
  std::string item(unsigned index) const;  // a property's name; "" past the end
  std::string cssText() const;
  bool setCssText(std::string_view cssText) const;

 private:
  friend struct internal::Access;
  std::shared_ptr<internal::StyleRef> ref_;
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

// https://developer.mozilla.org/docs/Web/API/DOMRect
// A rectangle in CSS pixels.
class DOMRect {
 public:
  DOMRect() = default;
  DOMRect(double x, double y, double width, double height)
      : x_(x), y_(y), width_(width), height_(height) {}

  double x() const { return x_; }
  double y() const { return y_; }
  double width() const { return width_; }
  double height() const { return height_; }
  double left() const { return width_ < 0 ? x_ + width_ : x_; }
  double top() const { return height_ < 0 ? y_ + height_ : y_; }
  double right() const { return width_ < 0 ? x_ : x_ + width_; }
  double bottom() const { return height_ < 0 ? y_ : y_ + height_; }

 private:
  double x_ = 0;
  double y_ = 0;
  double width_ = 0;
  double height_ = 0;
};

// https://developer.mozilla.org/docs/Web/API/HTMLElement/focus#options
struct FocusOptions {
  bool preventScroll = false;
  std::optional<bool> focusVisible;  // force the focus ring on or off
};

// https://developer.mozilla.org/docs/Web/API/Element/scrollTo#options
struct ScrollToOptions {
  std::optional<double> left;  // unset: don't scroll in that direction
  std::optional<double> top;
  std::string_view behavior = "auto";  // "auto", "instant" or "smooth"
};

// https://developer.mozilla.org/docs/Web/API/Element/scrollIntoView#options
struct ScrollIntoViewOptions {
  std::string_view behavior = "auto";  // "auto", "instant" or "smooth"
  std::string_view block = "start";    // "start", "center", "end", "nearest"
  std::string_view inlinePosition = "nearest";  // JavaScript: `inline`
};

// Style sheets ---------------------------------------------------------------

namespace internal {
// The base of handles to engine objects that aren't event targets: style
// sheets, ranges, the selection...
class ObjectHandle {
 public:
  ObjectHandle();
  ~ObjectHandle();
  ObjectHandle(const ObjectHandle&);
  ObjectHandle& operator=(const ObjectHandle&);

  // False for an empty handle, like null in JavaScript.
  explicit operator bool() const;
  bool operator==(const ObjectHandle& other) const;

 protected:
  friend struct Access;
  std::shared_ptr<ObjectRef> ref_;
};
}  // namespace internal

// https://developer.mozilla.org/docs/Web/API/CSSRule
class CSSRule : public internal::ObjectHandle {
 public:
  // CSSRule.type values.
  static constexpr int STYLE_RULE = 1;
  static constexpr int IMPORT_RULE = 3;
  static constexpr int MEDIA_RULE = 4;
  static constexpr int FONT_FACE_RULE = 5;
  static constexpr int KEYFRAMES_RULE = 7;
  static constexpr int KEYFRAME_RULE = 8;
  static constexpr int SUPPORTS_RULE = 12;

  int type() const;  // 0 for the newer kinds of rules
  std::string cssText() const;
  CSSRule parentRule() const;
  CSSStyleSheet parentStyleSheet() const;
  // The rules inside this one (@media, nesting...). JavaScript has this only
  // on the rules that can contain others.
  std::vector<CSSRule> cssRules() const;

  // Checked downcast; T is CSSStyleRule.
  template <typename T>
  T as() const;
};

// https://developer.mozilla.org/docs/Web/API/CSSStyleRule
// A selector and its declarations: `button { color: red }`.
class CSSStyleRule : public CSSRule {
 public:
  std::string selectorText() const;
  void setSelectorText(std::string_view selector) const;  // ignored if invalid
  CSSStyleDeclaration style() const;
};

template <>
CSSStyleRule CSSRule::as<CSSStyleRule>() const;

// https://developer.mozilla.org/docs/Web/API/CSSStyleSheet/CSSStyleSheet#options
struct CSSStyleSheetInit {
  std::string_view media = "";  // e.g. "(min-width: 600px)"; empty: always
  bool disabled = false;
};

// https://developer.mozilla.org/docs/Web/API/CSSStyleSheet
// A style sheet: built in code, or one of the page's (document.styleSheets()).
// To use one you built, give it to setAdoptedStyleSheets(). Changing the sheet
// later restyles everything that uses it, so one sheet can be a theme.
class CSSStyleSheet : public internal::ObjectHandle {
 public:
  CSSStyleSheet();  // an empty handle
  // JavaScript: new CSSStyleSheet() and then replaceSync(cssText).
  explicit CSSStyleSheet(std::string_view cssText,
                         const CSSStyleSheetInit& options = {});

  std::vector<CSSRule> cssRules() const;
  // These return false where JavaScript throws: an invalid rule or index.
  bool insertRule(std::string_view rule, unsigned index = 0) const;
  bool deleteRule(unsigned index) const;
  // Replaces all the rules. Only for sheets built in code.
  bool replaceSync(std::string_view cssText) const;
  bool disabled() const;
  void setDisabled(bool disabled) const;
  Node ownerNode() const;  // the <style> or <link>, if any
};

// Animation inputs -----------------------------------------------------------

// The options of one keyframe.
struct KeyframeOptions {
  std::optional<double> offset;  // 0 to 1; unset: evenly spaced
  std::string_view easing = "linear";  // until the next keyframe
  std::string_view composite = "auto";  // "replace", "add", "accumulate"
};

// One step of an animation: CSS properties and their values, written as
// {{"opacity", "0"}, {"transform", "scale(0.5)"}}. Names may be written as in
// CSS (background-color) or as in JavaScript (backgroundColor).
class Keyframe {
 public:
  using Properties = std::vector<std::pair<std::string, std::string>>;
  Keyframe(std::initializer_list<Properties::value_type> properties,
           const KeyframeOptions& options = {});
  Keyframe(Properties properties, const KeyframeOptions& options = {});
  ~Keyframe();
  Keyframe(const Keyframe&);
  Keyframe& operator=(const Keyframe&);

  const Properties& properties() const { return properties_; }
  const std::optional<double>& offset() const { return offset_; }
  const std::string& easing() const { return easing_; }
  const std::string& composite() const { return composite_; }

 private:
  Properties properties_;
  std::optional<double> offset_;
  std::string easing_;
  std::string composite_;
};

// https://developer.mozilla.org/docs/Web/API/Element/animate#options
struct KeyframeAnimationOptions {
  double duration = 0;  // of one iteration, in milliseconds
  double delay = 0;
  double endDelay = 0;
  double iterations = 1;  // INFINITY: forever
  double iterationStart = 0;
  std::string_view easing = "linear";     // "ease-in", "cubic-bezier(...)"...
  std::string_view direction = "normal";  // "reverse", "alternate"...
  // What applies before and after: "none", "forwards", "backwards", "both".
  std::string_view fill = "auto";
  std::string_view composite = "replace";  // "add", "accumulate"
  std::string_view id = "";
};

// https://developer.mozilla.org/docs/Web/API/Element/attachShadow#options
struct ShadowRootInit {
  std::string_view mode = "open";  // "closed": element.shadowRoot() is empty
  bool delegatesFocus = false;
  std::string_view slotAssignment = "named";  // "manual": use slot.assign()
  bool clonable = false;
  bool serializable = false;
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

  // Focus and activation. JavaScript has these on HTMLElement (some also on
  // SVGElement); here every element has them, and they do nothing on elements
  // that don't support them.
  void focus(const FocusOptions& options = {}) const;
  void blur() const;
  void click() const;  // simulates a mouse click
  int tabIndex() const;
  void setTabIndex(int index) const;
  bool hidden() const;
  void setHidden(bool hidden) const;
  std::string innerText() const;  // the text as rendered
  void setInnerText(std::string_view text) const;

  // Sends all of a pointer's events to this element until released, e.g.
  // while dragging. Return false if the pointer isn't active.
  bool setPointerCapture(int pointerId) const;
  bool releasePointerCapture(int pointerId) const;
  bool hasPointerCapture(int pointerId) const;

  // Measuring, in CSS pixels. These update the layout first if needed.
  DOMRect getBoundingClientRect() const;  // relative to the viewport
  std::vector<DOMRect> getClientRects() const;  // one per line or fragment
  int clientLeft() const;  // border widths
  int clientTop() const;
  int clientWidth() const;  // content and padding
  int clientHeight() const;
  int offsetLeft() const;  // relative to offsetParent()
  int offsetTop() const;
  int offsetWidth() const;  // with borders
  int offsetHeight() const;
  Element offsetParent() const;

  // Scrolling this element's content.
  int scrollWidth() const;  // full size of the content
  int scrollHeight() const;
  double scrollLeft() const;
  double scrollTop() const;
  void setScrollLeft(double left) const;
  void setScrollTop(double top) const;
  // Return false for an unknown behavior or position.
  bool scrollTo(double x, double y) const;
  bool scrollTo(const ScrollToOptions& options) const;
  bool scrollBy(double x, double y) const;
  bool scrollBy(const ScrollToOptions& options) const;
  // Scrolls the page (and other scrollers) until this element is visible.
  bool scrollIntoView(bool alignToTop = true) const;
  bool scrollIntoView(const ScrollIntoViewOptions& options) const;

  // Gives this element a shadow tree. An empty handle if it has one already
  // or can't have one (e.g. <input>).
  ShadowRoot attachShadow(const ShadowRootInit& options = {}) const;
  ShadowRoot shadowRoot() const;  // empty if there is none or it's closed
  std::string slot() const;  // the name of the slot this element goes to
  void setSlot(std::string_view name) const;
  HTMLSlotElement assignedSlot() const;

  // Animates CSS properties; returns the running animation, or an empty handle
  // for invalid input:
  //   el.animate({{{"opacity", "0"}}, {{"opacity", "1"}}}, {.duration = 300});
  Animation animate(const std::vector<Keyframe>& keyframes,
                    const KeyframeAnimationOptions& options) const;
  Animation animate(const std::vector<Keyframe>& keyframes,
                    double duration) const;
  // The animations running here, also those from CSS; with `subtree`, also in
  // the descendants.
  std::vector<Animation> getAnimations(bool subtree = false) const;

  // Popovers show above the rest of the page. They fire beforetoggle and
  // toggle. `popover` is "auto" (clicking outside closes it), "hint" or
  // "manual"; "" if this element isn't one. JavaScript has these on
  // HTMLElement.
  std::string popover() const;
  void setPopover(std::string_view popover) const;
  // False where JavaScript throws, e.g. not a popover. `source` is the button
  // that opens it.
  bool showPopover() const;
  bool showPopover(const Element& source) const;
  bool hidePopover() const;
  // Returns whether it is now open.
  bool togglePopover(std::optional<bool> force = std::nullopt) const;
};

// (DocumentOrShadowRoot): Document and ShadowRoot.
template <typename Self>
class DocumentOrShadowRoot {
 public:
  // The element with keyboard focus, or <body>; in a shadow root, empty if
  // the focus is elsewhere.
  Element activeElement() const;
  // The topmost element at a point of the viewport.
  Element elementFromPoint(double x, double y) const;
  std::vector<Element> elementsFromPoint(double x, double y) const;

  std::vector<CSSStyleSheet> styleSheets() const;  // from <style> and <link>
  // Sheets built in code. The document and its shadow roots can share them.
  std::vector<CSSStyleSheet> adoptedStyleSheets() const;
  // Replaces the list. Returns false, changing nothing, if a sheet wasn't built
  // in code or belongs to another document.
  bool setAdoptedStyleSheets(const std::vector<CSSStyleSheet>& sheets) const;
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
                 public NonElementParentNode<Document>,
                 public DocumentOrShadowRoot<Document> {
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

  Window defaultView() const;  // the document's window
  bool hasFocus() const;
  Range createRange() const;  // JavaScript: also new Range()
  Selection getSelection() const;
};

// Components -----------------------------------------------------------------

// https://developer.mozilla.org/docs/Web/API/ShadowRoot
// An element's private tree: styles and ids don't cross its border.
class ShadowRoot : public DocumentFragment,
                   public DocumentOrShadowRoot<ShadowRoot> {
 public:
  ShadowRoot();
  ~ShadowRoot();
  ShadowRoot(const ShadowRoot&);
  ShadowRoot& operator=(const ShadowRoot&);

  Element host() const;
  std::string mode() const;  // "open" or "closed"
  bool delegatesFocus() const;
  std::string slotAssignment() const;  // "named" or "manual"
  std::string innerHTML() const;
  bool setInnerHTML(std::string_view html) const;
};

// https://developer.mozilla.org/docs/Web/API/HTMLTemplateElement
// Markup to copy: content().cloneNode(true), then append the copy.
class HTMLTemplateElement : public Element {
 public:
  DocumentFragment content() const;
};

// https://developer.mozilla.org/docs/Web/API/HTMLSlotElement
// Where a shadow tree shows its host's children. Fires slotchange.
class HTMLSlotElement : public Element {
 public:
  std::string name() const;
  void setName(std::string_view name) const;
  // `flatten`: look through nested slots, and include fallback content.
  std::vector<Node> assignedNodes(bool flatten = false) const;
  std::vector<Element> assignedElements(bool flatten = false) const;
  // For shadow roots with slotAssignment "manual": elements and text nodes.
  bool assign(const std::vector<Node>& nodes) const;
};

// https://developer.mozilla.org/docs/Web/API/HTMLDialogElement
// Fires close, cancel (the user pressed Esc) and toggle.
class HTMLDialogElement : public Element {
 public:
  bool open() const;
  bool show() const;
  // Also blocks the rest of the page. False if it can't open now (it isn't in
  // the document, or is already open without showModal()).
  bool showModal() const;
  void close() const;
  void close(std::string_view returnValue) const;
  // Closes it as Esc does: a cancel listener can prevent it.
  void requestClose() const;
  std::string returnValue() const;
  void setReturnValue(std::string_view value) const;
  // How the user can close it: "any" (also by clicking outside),
  // "closerequest" (Esc) or "none".
  std::string closedBy() const;
  void setClosedBy(std::string_view closedBy) const;
};

// Animations -----------------------------------------------------------------

// https://developer.mozilla.org/docs/Web/API/Animation
// Created by element.animate(), or by the page's CSS (getAnimations()).
// Instead of JavaScript's `finished` promise, listen for the finish event:
// animation.addEventListener("finish", ...). It also fires cancel and remove.
class Animation : public EventTarget {
 public:
  std::string id() const;
  void setId(std::string_view id) const;
  std::string playState() const;  // "idle", "running", "paused" or "finished"
  bool pending() const;
  std::optional<double> currentTime() const;  // in milliseconds
  bool setCurrentTime(double time) const;
  double playbackRate() const;  // 1 normal, 2 twice as fast, -1 backwards
  bool setPlaybackRate(double rate) const;
  bool updatePlaybackRate(double rate) const;  // changes it without a jump

  // These return false where JavaScript throws.
  bool play() const;
  bool pause() const;
  bool reverse() const;
  bool finish() const;  // jumps to the end
  void cancel() const;  // removes the effect
  // Writes the current look into the element's inline style.
  bool commitStyles() const;
  void persist() const;
  std::string replaceState() const;  // "active", "removed" or "persisted"
};

// Ranges and selection -------------------------------------------------------

// https://developer.mozilla.org/docs/Web/API/Range
// A part of the document between two points. It follows changes to the tree.
// Offsets count children, or UTF-16 code units inside text. Methods that throw
// in JavaScript return false or an empty handle.
class Range : public internal::ObjectHandle {
 public:
  static constexpr int START_TO_START = 0;
  static constexpr int START_TO_END = 1;
  static constexpr int END_TO_END = 2;
  static constexpr int END_TO_START = 3;

  Node startContainer() const;
  unsigned startOffset() const;
  Node endContainer() const;
  unsigned endOffset() const;
  bool collapsed() const;  // whether it's empty
  Node commonAncestorContainer() const;

  bool setStart(const Node& node, unsigned offset) const;
  bool setEnd(const Node& node, unsigned offset) const;
  bool setStartBefore(const Node& node) const;
  bool setStartAfter(const Node& node) const;
  bool setEndBefore(const Node& node) const;
  bool setEndAfter(const Node& node) const;
  void collapse(bool toStart = false) const;
  bool selectNode(const Node& node) const;
  bool selectNodeContents(const Node& node) const;

  // -1, 0 or 1; empty if the ranges are in different trees.
  std::optional<int> compareBoundaryPoints(int how, const Range& other) const;
  std::optional<int> comparePoint(const Node& node, unsigned offset) const;
  bool isPointInRange(const Node& node, unsigned offset) const;
  bool intersectsNode(const Node& node) const;

  bool deleteContents() const;
  DocumentFragment extractContents() const;  // moves them out of the document
  DocumentFragment cloneContents() const;
  bool insertNode(const Node& node) const;
  bool surroundContents(const Node& newParent) const;
  DocumentFragment createContextualFragment(std::string_view html) const;
  Range cloneRange() const;

  std::string toString() const;  // the text inside
  DOMRect getBoundingClientRect() const;
  std::vector<DOMRect> getClientRects() const;
};

// https://developer.mozilla.org/docs/Web/API/Selection
// What the user has selected, or the text cursor (document.getSelection()).
// The document fires selectionchange when it changes.
class Selection : public internal::ObjectHandle {
 public:
  Node anchorNode() const;  // where the selection began
  unsigned anchorOffset() const;
  Node focusNode() const;  // where it ends, maybe before the anchor
  unsigned focusOffset() const;
  bool isCollapsed() const;
  unsigned rangeCount() const;  // 0 or 1
  std::string type() const;       // "None", "Caret" or "Range"
  std::string direction() const;  // "forward", "backward" or "none"
  std::string toString() const;   // the selected text

  Range getRangeAt(unsigned index) const;
  void addRange(const Range& range) const;  // ignored if there is one already
  bool removeRange(const Range& range) const;
  void removeAllRanges() const;

  bool collapse(const Node& node, unsigned offset = 0) const;  // sets the cursor
  bool collapseToStart() const;
  bool collapseToEnd() const;
  bool extend(const Node& node, unsigned offset = 0) const;
  bool setBaseAndExtent(const Node& anchor,
                        unsigned anchorOffset,
                        const Node& focus,
                        unsigned focusOffset) const;
  bool selectAllChildren(const Node& node) const;
  bool containsNode(const Node& node, bool allowPartial = false) const;
  void deleteFromDocument() const;
  // E.g. modify("extend", "forward", "word").
  void modify(std::string_view alter,
              std::string_view direction,
              std::string_view granularity) const;
};

// Drag and drop, clipboard ---------------------------------------------------

// https://developer.mozilla.org/docs/Web/API/File
// A file the user dropped or pasted.
class File : public internal::ObjectHandle {
 public:
  std::string name() const;
  // Where it is on disk. JavaScript doesn't tell pages this.
  std::string path() const;
  std::string type() const;  // MIME type, guessed from the name; may be ""
  uint64_t size() const;
  double lastModified() const;  // milliseconds since 1970
};

// https://developer.mozilla.org/docs/Web/API/DataTransfer
// The data of a drag, copy, cut or paste. Use an event's one only inside its
// listener. The data can be read in drop and paste, and written in dragstart,
// copy and cut.
class DataTransfer : public internal::ObjectHandle {
 public:
  DataTransfer();  // an empty handle
  // JavaScript: new DataTransfer().
  static DataTransfer create();

  std::string dropEffect() const;  // "none", "copy", "move" or "link"
  void setDropEffect(std::string_view effect) const;
  std::string effectAllowed() const;  // "all", "copyMove"...
  void setEffectAllowed(std::string_view effect) const;
  std::vector<std::string> types() const;  // "text/plain", "Files"...
  // `format` is a MIME type; "text" means text/plain.
  std::string getData(std::string_view format) const;
  void setData(std::string_view format, std::string_view data) const;
  void clearData() const;
  void clearData(std::string_view format) const;
  // The picture that follows the pointer; x, y: where the pointer holds it.
  void setDragImage(const Element& image, int x, int y) const;
  std::vector<File> files() const;
};

// Forms ----------------------------------------------------------------------
//
// Get one with as<T>(): document.getElementById("name").as<HTMLInputElement>().
// Setting a value from code fires no input or change event, as in JavaScript.

// What all form controls share: HTMLInputElement, HTMLTextAreaElement,
// HTMLSelectElement and HTMLButtonElement.
template <typename Self>
class FormControl {
 public:
  std::string name() const;
  void setName(std::string_view name) const;
  std::string type() const;  // "text", "checkbox", "select-one", "submit"...
  bool disabled() const;
  void setDisabled(bool disabled) const;
  HTMLFormElement form() const;

  // https://developer.mozilla.org/docs/Web/HTML/Guides/Constraint_validation
  bool willValidate() const;
  bool checkValidity() const;   // fires `invalid` if not valid
  bool reportValidity() const;  // also shows the problem to the user
  std::string validationMessage() const;
  void setCustomValidity(std::string_view message) const;  // "" clears it
};

// What text fields share: HTMLInputElement and HTMLTextAreaElement.
template <typename Self>
class TextControl {
 public:
  std::string value() const;
  bool setValue(std::string_view value) const;
  std::string defaultValue() const;
  void setDefaultValue(std::string_view value) const;
  std::string placeholder() const;
  void setPlaceholder(std::string_view text) const;
  bool readOnly() const;
  void setReadOnly(bool readOnly) const;
  bool required() const;
  void setRequired(bool required) const;

  void select() const;  // selects all the text
  // In UTF-16 code units. Empty for input types without a text selection.
  std::optional<unsigned> selectionStart() const;
  std::optional<unsigned> selectionEnd() const;
  // `direction` is "forward", "backward" or "none".
  bool setSelectionRange(unsigned start,
                         unsigned end,
                         std::string_view direction = "none") const;
  // Replaces the selected text.
  bool setRangeText(std::string_view replacement) const;
};

// https://developer.mozilla.org/docs/Web/API/HTMLInputElement
class HTMLInputElement : public Element,
                         public FormControl<HTMLInputElement>,
                         public TextControl<HTMLInputElement> {
 public:
  HTMLInputElement();
  ~HTMLInputElement();
  HTMLInputElement(const HTMLInputElement&);
  HTMLInputElement& operator=(const HTMLInputElement&);

  void setType(std::string_view type) const;
  bool checked() const;
  void setChecked(bool checked) const;
  bool indeterminate() const;
  void setIndeterminate(bool indeterminate) const;
  // Number, range and date types. NaN if the value isn't a number.
  double valueAsNumber() const;
  bool setValueAsNumber(double value) const;
  std::string min() const;
  void setMin(std::string_view min) const;
  std::string max() const;
  void setMax(std::string_view max) const;
  std::string step() const;
  void setStep(std::string_view step) const;
  bool stepUp(int n = 1) const;
  bool stepDown(int n = 1) const;
};

// https://developer.mozilla.org/docs/Web/API/HTMLTextAreaElement
class HTMLTextAreaElement : public Element,
                            public FormControl<HTMLTextAreaElement>,
                            public TextControl<HTMLTextAreaElement> {
 public:
  HTMLTextAreaElement();
  ~HTMLTextAreaElement();
  HTMLTextAreaElement(const HTMLTextAreaElement&);
  HTMLTextAreaElement& operator=(const HTMLTextAreaElement&);

  unsigned textLength() const;
};

// https://developer.mozilla.org/docs/Web/API/HTMLButtonElement
class HTMLButtonElement : public Element,
                          public FormControl<HTMLButtonElement> {
 public:
  HTMLButtonElement();
  ~HTMLButtonElement();
  HTMLButtonElement(const HTMLButtonElement&);
  HTMLButtonElement& operator=(const HTMLButtonElement&);

  void setType(std::string_view type) const;  // "submit", "reset", "button"
  std::string value() const;
  void setValue(std::string_view value) const;
};

// https://developer.mozilla.org/docs/Web/API/HTMLSelectElement
class HTMLSelectElement : public Element,
                          public FormControl<HTMLSelectElement> {
 public:
  HTMLSelectElement();
  ~HTMLSelectElement();
  HTMLSelectElement(const HTMLSelectElement&);
  HTMLSelectElement& operator=(const HTMLSelectElement&);

  std::string value() const;
  void setValue(std::string_view value) const;
  int selectedIndex() const;  // -1 if none
  void setSelectedIndex(int index) const;
  std::vector<HTMLOptionElement> options() const;
  std::vector<HTMLOptionElement> selectedOptions() const;
  unsigned length() const;
  bool multiple() const;
  void setMultiple(bool multiple) const;
  bool required() const;
  void setRequired(bool required) const;
};

// https://developer.mozilla.org/docs/Web/API/HTMLOptionElement
class HTMLOptionElement : public Element {
 public:
  std::string value() const;
  void setValue(std::string_view value) const;
  std::string text() const;
  void setText(std::string_view text) const;
  std::string label() const;
  int index() const;
  bool selected() const;
  void setSelected(bool selected) const;
  bool disabled() const;
  void setDisabled(bool disabled) const;
};

// https://developer.mozilla.org/docs/Web/API/HTMLFormElement
class HTMLFormElement : public Element {
 public:
  std::string name() const;
  std::vector<Element> elements() const;
  unsigned length() const;
  // Submits as if the user did: checks validity and fires `submit`. Returns
  // false if `submitter` isn't a submit button of this form.
  bool requestSubmit() const;
  bool requestSubmit(const Element& submitter) const;
  void submit() const;  // skips validation and the submit event
  void reset() const;
  bool checkValidity() const;
  bool reportValidity() const;
};

// Window ----------------------------------------------------------------------

// https://developer.mozilla.org/docs/Web/API/MediaQueryList
// Fires `change` when the result changes.
class MediaQueryList : public EventTarget {
 public:
  bool matches() const;
  std::string media() const;
};

// https://developer.mozilla.org/docs/Web/API/Clipboard
// The system clipboard. JavaScript's methods return promises and may ask the
// user; these work at once.
class Clipboard {
 public:
  Clipboard();
  ~Clipboard();
  Clipboard(const Clipboard&);
  Clipboard& operator=(const Clipboard&);

  std::string readText() const;
  bool writeText(std::string_view text) const;

 private:
  friend class Navigator;
  EventTarget window_;
};

// https://developer.mozilla.org/docs/Web/API/Navigator
class Navigator {
 public:
  Navigator();
  ~Navigator();
  Navigator(const Navigator&);
  Navigator& operator=(const Navigator&);

  Clipboard clipboard() const;

 private:
  friend class Window;
  EventTarget window_;
};

// https://developer.mozilla.org/docs/Web/API/Window
class Window : public EventTarget {
 public:
  Document document() const;

  // Sizes in CSS pixels.
  int innerWidth() const;
  int innerHeight() const;
  int outerWidth() const;
  int outerHeight() const;
  double devicePixelRatio() const;

  double scrollX() const;
  double scrollY() const;
  bool scrollTo(double x, double y) const;
  bool scrollTo(const ScrollToOptions& options) const;
  bool scrollBy(double x, double y) const;
  bool scrollBy(const ScrollToOptions& options) const;

  // The styles actually applied to an element; `pseudoElement` can be
  // "::before", "::after"...
  CSSStyleDeclaration getComputedStyle(const Element& element,
                                       std::string_view pseudoElement = "") const;
  MediaQueryList matchMedia(std::string_view query) const;
  Selection getSelection() const;
  Navigator navigator() const;

  // Return an id for the matching clear or cancel function; 0 if the page is
  // gone. Delays are in milliseconds.
  int setTimeout(std::function<void()> callback, double delay = 0) const;
  int setInterval(std::function<void()> callback, double delay = 0) const;
  void clearTimeout(int id) const;
  void clearInterval(int id) const;
  // Runs `callback` before the next repaint, with the frame's time in
  // milliseconds.
  int requestAnimationFrame(std::function<void(double time)> callback) const;
  void cancelAnimationFrame(int id) const;
};

// The window of the page whose code is running, like JavaScript's global
// `window`. Empty outside kenoMain() and the functions given to the API.
Window window();

// Global functions, as in JavaScript: short for window().setTimeout()...
int setTimeout(std::function<void()> callback, double delay = 0);
int setInterval(std::function<void()> callback, double delay = 0);
void clearTimeout(int id);
void clearInterval(int id);
int requestAnimationFrame(std::function<void(double time)> callback);
void cancelAnimationFrame(int id);
CSSStyleDeclaration getComputedStyle(const Element& element,
                                     std::string_view pseudoElement = "");
MediaQueryList matchMedia(std::string_view query);
Selection getSelection();
Navigator navigator();

// Threads ---------------------------------------------------------------------

namespace internal {
std::shared_ptr<ChannelRef> OpenChannel(std::function<void(void*)> receive);
bool PostToChannel(const std::shared_ptr<ChannelRef>& channel,
                   std::shared_ptr<void> message);
void CloseChannel(const std::shared_ptr<ChannelRef>& channel);
}  // namespace internal

// A pipe from any thread to the page, like a JavaScript worker's
// postMessage(). Create it on the main thread with the function that receives
// the messages, then copy it into your threads:
//
//   Channel<int> progress([bar](int percent) {       // main thread
//     bar.style().setProperty("width", std::to_string(percent) + "%");
//   });
//   std::thread([progress] {                         // any other thread
//     for (int i = 0; i <= 100 && progress.postMessage(i); ++i) work();
//   }).detach();
//
// Messages arrive in order, one at a time, on the main thread. Send plain
// data: DOM handles must never be in a message or captured by the other
// thread. To run code instead, send functions: Channel<std::function<void()>>.
template <typename T>
class Channel {
 public:
  Channel() = default;
  explicit Channel(std::function<void(T message)> onMessage)
      : ref_(internal::OpenChannel(
            [onMessage = std::move(onMessage)](void* message) {
              onMessage(std::move(*static_cast<T*>(message)));
            })) {}

  // Callable from any thread. Returns false once the channel is closed, which
  // also happens when the page goes away: a good moment to stop the thread.
  bool postMessage(T message) const {
    return internal::PostToChannel(ref_,
                                   std::make_shared<T>(std::move(message)));
  }
  // Callable from any thread. Messages that haven't arrived yet are dropped.
  void close() const { internal::CloseChannel(ref_); }

 private:
  std::shared_ptr<internal::ChannelRef> ref_;
};

// Observers -------------------------------------------------------------------
//
// Create them with the function to call. Like in JavaScript, an observer that
// is watching something stays alive without a handle, until disconnect() or
// until the page goes away.

// https://developer.mozilla.org/docs/Web/API/MutationObserver/observe#options
struct MutationObserverInit {
  bool childList = false;  // children added or removed
  bool subtree = false;    // also watch all descendants
  // Unset: on if the matching options below are used.
  std::optional<bool> attributes;
  std::optional<bool> characterData;  // text changes
  bool attributeOldValue = false;
  bool characterDataOldValue = false;
  std::vector<std::string> attributeFilter;  // only these; empty: all
};

// https://developer.mozilla.org/docs/Web/API/MutationRecord
class MutationRecord {
 public:
  MutationRecord();
  ~MutationRecord();
  MutationRecord(const MutationRecord&);
  MutationRecord& operator=(const MutationRecord&);

  const std::string& type() const { return type_; }  // "childList", "attributes"
                                                     // or "characterData"
  const Node& target() const { return target_; }
  const std::vector<Node>& addedNodes() const { return added_nodes_; }
  const std::vector<Node>& removedNodes() const { return removed_nodes_; }
  const Node& previousSibling() const { return previous_sibling_; }
  const Node& nextSibling() const { return next_sibling_; }
  const std::string& attributeName() const { return attribute_name_; }
  const std::optional<std::string>& oldValue() const { return old_value_; }

 private:
  friend struct internal::Access;
  std::string type_;
  Node target_;
  std::vector<Node> added_nodes_;
  std::vector<Node> removed_nodes_;
  Node previous_sibling_;
  Node next_sibling_;
  std::string attribute_name_;
  std::optional<std::string> old_value_;
};

// https://developer.mozilla.org/docs/Web/API/MutationObserver
// Reports changes to the DOM tree, after the code that made them has finished.
class MutationObserver {
 public:
  using Callback = std::function<void(const std::vector<MutationRecord>& records,
                                      const MutationObserver& observer)>;
  MutationObserver();  // an empty handle
  explicit MutationObserver(Callback callback);
  ~MutationObserver();
  MutationObserver(const MutationObserver&);
  MutationObserver& operator=(const MutationObserver&);
  explicit operator bool() const;

  // Returns false for options JavaScript rejects (e.g. nothing to watch).
  bool observe(const Node& target, const MutationObserverInit& options) const;
  void disconnect() const;
  // The changes not reported yet; they won't be reported again.
  std::vector<MutationRecord> takeRecords() const;

 private:
  friend struct internal::Access;
  std::shared_ptr<internal::MutationObserverRef> ref_;
};

// https://developer.mozilla.org/docs/Web/API/ResizeObserver/observe#options
struct ResizeObserverOptions {
  // "content-box", "border-box" or "device-pixel-content-box".
  std::string_view box = "content-box";
};

// https://developer.mozilla.org/docs/Web/API/ResizeObserverSize
struct ResizeObserverSize {
  double inlineSize = 0;  // width, in horizontal writing modes
  double blockSize = 0;   // height, in horizontal writing modes
};

// https://developer.mozilla.org/docs/Web/API/ResizeObserverEntry
class ResizeObserverEntry {
 public:
  ResizeObserverEntry();
  ~ResizeObserverEntry();
  ResizeObserverEntry(const ResizeObserverEntry&);
  ResizeObserverEntry& operator=(const ResizeObserverEntry&);

  const Element& target() const { return target_; }
  const DOMRect& contentRect() const { return content_rect_; }
  // One per fragment; almost always exactly one.
  const std::vector<ResizeObserverSize>& contentBoxSize() const {
    return content_box_size_;
  }
  const std::vector<ResizeObserverSize>& borderBoxSize() const {
    return border_box_size_;
  }

 private:
  friend struct internal::Access;
  Element target_;
  DOMRect content_rect_;
  std::vector<ResizeObserverSize> content_box_size_;
  std::vector<ResizeObserverSize> border_box_size_;
};

// https://developer.mozilla.org/docs/Web/API/ResizeObserver
// Reports elements whose size changed, and once when you start watching.
class ResizeObserver {
 public:
  using Callback =
      std::function<void(const std::vector<ResizeObserverEntry>& entries,
                         const ResizeObserver& observer)>;
  ResizeObserver();  // an empty handle
  explicit ResizeObserver(Callback callback);
  ~ResizeObserver();
  ResizeObserver(const ResizeObserver&);
  ResizeObserver& operator=(const ResizeObserver&);
  explicit operator bool() const;

  // Returns false for an empty target or an unknown box.
  bool observe(const Element& target,
               const ResizeObserverOptions& options = {}) const;
  void unobserve(const Element& target) const;
  void disconnect() const;

 private:
  friend struct internal::Access;
  std::shared_ptr<internal::ResizeObserverRef> ref_;
};

// https://developer.mozilla.org/docs/Web/API/IntersectionObserver/IntersectionObserver#options
struct IntersectionObserverInit {
  Element root;  // a scrolling ancestor; empty: the viewport
  std::string_view rootMargin = "0px";
  std::vector<double> threshold;  // visible parts to report at, 0 to 1; empty: 0
};

// https://developer.mozilla.org/docs/Web/API/IntersectionObserverEntry
class IntersectionObserverEntry {
 public:
  IntersectionObserverEntry();
  ~IntersectionObserverEntry();
  IntersectionObserverEntry(const IntersectionObserverEntry&);
  IntersectionObserverEntry& operator=(const IntersectionObserverEntry&);

  const Element& target() const { return target_; }
  bool isIntersecting() const { return is_intersecting_; }
  double intersectionRatio() const { return intersection_ratio_; }
  const DOMRect& boundingClientRect() const { return bounding_client_rect_; }
  const DOMRect& intersectionRect() const { return intersection_rect_; }
  const std::optional<DOMRect>& rootBounds() const { return root_bounds_; }
  double time() const { return time_; }

 private:
  friend struct internal::Access;
  Element target_;
  bool is_intersecting_ = false;
  double intersection_ratio_ = 0;
  DOMRect bounding_client_rect_;
  DOMRect intersection_rect_;
  std::optional<DOMRect> root_bounds_;
  double time_ = 0;
};

// https://developer.mozilla.org/docs/Web/API/IntersectionObserver
// Reports elements that become visible or hidden by scrolling, and once when
// you start watching.
class IntersectionObserver {
 public:
  using Callback =
      std::function<void(const std::vector<IntersectionObserverEntry>& entries,
                         const IntersectionObserver& observer)>;
  IntersectionObserver();  // an empty handle
  // Creates an empty handle for an invalid margin or threshold.
  explicit IntersectionObserver(Callback callback,
                                const IntersectionObserverInit& options = {});
  ~IntersectionObserver();
  IntersectionObserver(const IntersectionObserver&);
  IntersectionObserver& operator=(const IntersectionObserver&);
  explicit operator bool() const;

  bool observe(const Element& target) const;
  void unobserve(const Element& target) const;
  void disconnect() const;
  std::vector<IntersectionObserverEntry> takeRecords() const;

 private:
  friend struct internal::Access;
  std::shared_ptr<internal::IntersectionObserverRef> ref_;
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
template <>
HTMLInputElement EventTarget::as<HTMLInputElement>() const;
template <>
HTMLTextAreaElement EventTarget::as<HTMLTextAreaElement>() const;
template <>
HTMLButtonElement EventTarget::as<HTMLButtonElement>() const;
template <>
HTMLSelectElement EventTarget::as<HTMLSelectElement>() const;
template <>
HTMLOptionElement EventTarget::as<HTMLOptionElement>() const;
template <>
HTMLFormElement EventTarget::as<HTMLFormElement>() const;
template <>
Window EventTarget::as<Window>() const;
template <>
MediaQueryList EventTarget::as<MediaQueryList>() const;
template <>
ShadowRoot EventTarget::as<ShadowRoot>() const;
template <>
HTMLTemplateElement EventTarget::as<HTMLTemplateElement>() const;
template <>
HTMLSlotElement EventTarget::as<HTMLSlotElement>() const;
template <>
HTMLDialogElement EventTarget::as<HTMLDialogElement>() const;
template <>
Animation EventTarget::as<Animation>() const;

// Scripts ---------------------------------------------------------------------

// A <script> element that is about to run.
class ScriptContext {
 public:
  Element element() const { return element_; }
  Document document() const;

  // The file that `src` refers to, as a full path (UTF-8). Empty for a script
  // written inside the page.
  const std::string& path() const { return path_; }

  // The file's contents, or the text inside the element. Empty, with a message
  // in the log, if the file can't be read.
  std::string source() const;

 private:
  friend struct internal::Access;
  Element element_;
  std::string path_;
};

using ScriptHandler = std::function<void(const ScriptContext& script)>;

namespace scripts {

// Makes `handler` run the page's <script> elements of one kind, which can be C
// functions, Python, a bytecode of your own... `match` is either an extension
// of the `src` file (".py") or a `type` attribute ("text/python"); the type goes
// first if both have a handler. Upper and lower case are the same. A second
// handler for the same `match` replaces the first.
//
//   int main(int argc, char** argv) {
//     scripts::handle(".py", [](const ScriptContext& script) {
//       python.run(script.source(), script.document());
//     });
//     return run(argc, argv, {.page = "ui/index.html"});
//   }
//
// Call it in main() before run(), because scripts run before kenoMain(). As in
// a browser, a script runs as soon as its element is parsed: the elements above
// it exist, the ones below don't yet. With `defer` and `src` it runs after the
// page is parsed, just before kenoMain(). Scripts that you create and add to the
// page run at once; those that come from setInnerHTML() never do. Unlike in a
// browser, scripts don't wait for style sheet files above them: measure
// elements in kenoMain() or later.
//
// Only the main frame's scripts run. They have all your program's rights, so
// use only files that you trust.
void handle(std::string_view match, ScriptHandler handler);

}  // namespace scripts

// How run() starts the engine.
struct LaunchOptions {
  // The HTML file to open (UTF-8). A relative path starts at the program's own
  // folder, wherever it is started from. Empty: the file given on the command
  // line.
  std::string page;

  // true: everything runs in your program's process. Uses much less memory, and
  // kenoMain() sees the same data as main(), though on another thread: use a
  // Channel to reach the page.
  // false: Chromium's usual separate processes. Each one starts your program
  // again, so main() should do nothing before run(), and kenoMain() runs in a
  // different process than your main().
  // kenochrome.dll only supports true, which is its default.
#if defined(KENO_WITH_ENGINE)
  bool singleProcess = false;
#else
  bool singleProcess = true;
#endif

  // true: draw with the GPU. false: draw on the CPU, which uses less memory.
  bool gpu = true;

  // true: the window stays empty until the page's scripts and kenoMain() have
  // finished, so nobody sees a half-built page. CSS transitions don't run until
  // then: start one that should be seen in requestAnimationFrame(). false: show
  // the page while it loads.
  bool hideUntilReady = true;
};

// Opens the window and returns when it is closed, with the exit code for
// main() to return. Call it once, from main(), with main()'s own arguments:
//
//   int main(int argc, char** argv) {
//     return keno::run(argc, argv, {.page = "ui/index.html",
//                                   .singleProcess = true});
//   }
//
// Pages can only use local files: http, https and every other network request
// fails.
int run(int argc, char** argv, const LaunchOptions& options = {});

}  // namespace keno

// Your program's entry point in the page, which you define. kenochrome calls it
// once the main frame's document is parsed (when JavaScript's DOMContentLoaded
// fires), for every page loaded in the main frame.
void kenoMain(keno::Document document);

#if !defined(KENO_WITH_ENGINE)
#include "../dll/keno_client.h"
#endif

#endif  // KENOCHROME_API_KENOAPI_H_
