// Copyright 2026 George Raftopoulos
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

// Generated from api/KenoApi.h by tools/gen_c_api.py. Don't edit.

// Included only by keno_client.h.

#ifndef KENOCHROME_DLL_KENO_CLIENT_DOM_H_
#define KENOCHROME_DLL_KENO_CLIENT_DOM_H_

namespace keno {

namespace internal {

// Points into the options, which must outlive it.
struct CEventInit {
  explicit CEventInit(const EventInit& o) {
    value.bubbles = o.bubbles;
    value.cancelable = o.cancelable;
    value.composed = o.composed;
  }
  KenoEventInit value = {};
};

// Points into the options, which must outlive it.
struct CAddEventListenerOptions {
  explicit CAddEventListenerOptions(const AddEventListenerOptions& o) {
    value.capture = o.capture;
    value.once = o.once;
    value.passive = ToC(o.passive);
  }
  KenoAddEventListenerOptions value = {};
};

// Points into the options, which must outlive it.
struct CFocusOptions {
  explicit CFocusOptions(const FocusOptions& o) {
    value.preventScroll = o.preventScroll;
    value.focusVisible = ToC(o.focusVisible);
  }
  KenoFocusOptions value = {};
};

// Points into the options, which must outlive it.
struct CScrollToOptions {
  explicit CScrollToOptions(const ScrollToOptions& o) {
    value.left = ToC(o.left);
    value.top = ToC(o.top);
    value.behavior = ToC(o.behavior);
  }
  KenoScrollToOptions value = {};
};

// Points into the options, which must outlive it.
struct CScrollIntoViewOptions {
  explicit CScrollIntoViewOptions(const ScrollIntoViewOptions& o) {
    value.behavior = ToC(o.behavior);
    value.block = ToC(o.block);
    value.inlinePosition = ToC(o.inlinePosition);
  }
  KenoScrollIntoViewOptions value = {};
};

// Points into the options, which must outlive it.
struct CCSSStyleSheetInit {
  explicit CCSSStyleSheetInit(const CSSStyleSheetInit& o) {
    value.media = ToC(o.media);
    value.disabled = o.disabled;
  }
  KenoCSSStyleSheetInit value = {};
};

// Points into the options, which must outlive it.
struct CKeyframeAnimationOptions {
  explicit CKeyframeAnimationOptions(const KeyframeAnimationOptions& o) {
    value.duration = o.duration;
    value.delay = o.delay;
    value.endDelay = o.endDelay;
    value.iterations = o.iterations;
    value.iterationStart = o.iterationStart;
    value.easing = ToC(o.easing);
    value.direction = ToC(o.direction);
    value.fill = ToC(o.fill);
    value.composite = ToC(o.composite);
    value.id = ToC(o.id);
  }
  KenoKeyframeAnimationOptions value = {};
};

// Points into the options, which must outlive it.
struct CShadowRootInit {
  explicit CShadowRootInit(const ShadowRootInit& o) {
    value.mode = ToC(o.mode);
    value.delegatesFocus = o.delegatesFocus;
    value.slotAssignment = ToC(o.slotAssignment);
    value.clonable = o.clonable;
    value.serializable = o.serializable;
  }
  KenoShadowRootInit value = {};
};

// Points into the options, which must outlive it.
struct CMutationObserverInit {
  explicit CMutationObserverInit(const MutationObserverInit& o) {
    value.childList = o.childList;
    value.subtree = o.subtree;
    value.attributes = ToC(o.attributes);
    value.characterData = ToC(o.characterData);
    value.attributeOldValue = o.attributeOldValue;
    value.characterDataOldValue = o.characterDataOldValue;
    attributeFilter = ToCList(o.attributeFilter);
    value.attributeFilter = attributeFilter.data();
    value.attributeFilterCount = attributeFilter.size();
  }
  KenoMutationObserverInit value = {};
  std::vector<KenoStr> attributeFilter;
};

// Points into the options, which must outlive it.
struct CResizeObserverOptions {
  explicit CResizeObserverOptions(const ResizeObserverOptions& o) {
    value.box = ToC(o.box);
  }
  KenoResizeObserverOptions value = {};
};

// Points into the options, which must outlive it.
struct CIntersectionObserverInit {
  explicit CIntersectionObserverInit(const IntersectionObserverInit& o) {
    value.root = Access::Raw(o.root);
    value.rootMargin = ToC(o.rootMargin);
    value.threshold = o.threshold.data();
    value.thresholdCount = o.threshold.size();
  }
  KenoIntersectionObserverInit value = {};
};

}  // namespace internal

// Constructors, copies and destructors
inline Event::Event() = default;
inline Event::~Event() = default;
inline Event::Event(const Event&) = default;
inline Event& Event::operator=(const Event&) = default;
inline EventListener::EventListener() = default;
inline EventListener::~EventListener() = default;
inline EventListener::EventListener(const EventListener&) = default;
inline EventListener& EventListener::operator=(const EventListener&) = default;
inline EventTarget::EventTarget() = default;
inline EventTarget::~EventTarget() = default;
inline EventTarget::EventTarget(const EventTarget&) = default;
inline EventTarget& EventTarget::operator=(const EventTarget&) = default;
inline NodeOrString::~NodeOrString() = default;
inline NodeOrString::NodeOrString(const NodeOrString&) = default;
inline NodeOrString& NodeOrString::operator=(const NodeOrString&) = default;
inline CharacterData::CharacterData() = default;
inline CharacterData::~CharacterData() = default;
inline CharacterData::CharacterData(const CharacterData&) = default;
inline CharacterData& CharacterData::operator=(const CharacterData&) = default;
inline CSSStyleDeclaration::CSSStyleDeclaration() = default;
inline CSSStyleDeclaration::~CSSStyleDeclaration() = default;
inline CSSStyleDeclaration::CSSStyleDeclaration(const CSSStyleDeclaration&) = default;
inline CSSStyleDeclaration& CSSStyleDeclaration::operator=(const CSSStyleDeclaration&) = default;
inline DOMTokenList::DOMTokenList() = default;
inline DOMTokenList::~DOMTokenList() = default;
inline DOMTokenList::DOMTokenList(const DOMTokenList&) = default;
inline DOMTokenList& DOMTokenList::operator=(const DOMTokenList&) = default;
inline DOMStringMap::DOMStringMap() = default;
inline DOMStringMap::~DOMStringMap() = default;
inline DOMStringMap::DOMStringMap(const DOMStringMap&) = default;
inline DOMStringMap& DOMStringMap::operator=(const DOMStringMap&) = default;
inline internal::ObjectHandle::ObjectHandle() = default;
inline internal::ObjectHandle::~ObjectHandle() = default;
inline internal::ObjectHandle::ObjectHandle(const ObjectHandle&) = default;
inline internal::ObjectHandle& internal::ObjectHandle::operator=(const ObjectHandle&) = default;
inline CSSStyleSheet::CSSStyleSheet() = default;
inline Keyframe::~Keyframe() = default;
inline Keyframe::Keyframe(const Keyframe&) = default;
inline Keyframe& Keyframe::operator=(const Keyframe&) = default;
inline Element::Element() = default;
inline Element::~Element() = default;
inline Element::Element(const Element&) = default;
inline Element& Element::operator=(const Element&) = default;
inline DocumentFragment::DocumentFragment() = default;
inline DocumentFragment::~DocumentFragment() = default;
inline DocumentFragment::DocumentFragment(const DocumentFragment&) = default;
inline DocumentFragment& DocumentFragment::operator=(const DocumentFragment&) = default;
inline Document::Document() = default;
inline Document::~Document() = default;
inline Document::Document(const Document&) = default;
inline Document& Document::operator=(const Document&) = default;
inline ShadowRoot::ShadowRoot() = default;
inline ShadowRoot::~ShadowRoot() = default;
inline ShadowRoot::ShadowRoot(const ShadowRoot&) = default;
inline ShadowRoot& ShadowRoot::operator=(const ShadowRoot&) = default;
inline DataTransfer::DataTransfer() = default;
inline HTMLInputElement::HTMLInputElement() = default;
inline HTMLInputElement::~HTMLInputElement() = default;
inline HTMLInputElement::HTMLInputElement(const HTMLInputElement&) = default;
inline HTMLInputElement& HTMLInputElement::operator=(const HTMLInputElement&) = default;
inline HTMLTextAreaElement::HTMLTextAreaElement() = default;
inline HTMLTextAreaElement::~HTMLTextAreaElement() = default;
inline HTMLTextAreaElement::HTMLTextAreaElement(const HTMLTextAreaElement&) = default;
inline HTMLTextAreaElement& HTMLTextAreaElement::operator=(const HTMLTextAreaElement&) = default;
inline HTMLButtonElement::HTMLButtonElement() = default;
inline HTMLButtonElement::~HTMLButtonElement() = default;
inline HTMLButtonElement::HTMLButtonElement(const HTMLButtonElement&) = default;
inline HTMLButtonElement& HTMLButtonElement::operator=(const HTMLButtonElement&) = default;
inline HTMLSelectElement::HTMLSelectElement() = default;
inline HTMLSelectElement::~HTMLSelectElement() = default;
inline HTMLSelectElement::HTMLSelectElement(const HTMLSelectElement&) = default;
inline HTMLSelectElement& HTMLSelectElement::operator=(const HTMLSelectElement&) = default;
inline Clipboard::Clipboard() = default;
inline Clipboard::~Clipboard() = default;
inline Clipboard::Clipboard(const Clipboard&) = default;
inline Clipboard& Clipboard::operator=(const Clipboard&) = default;
inline Navigator::Navigator() = default;
inline Navigator::~Navigator() = default;
inline Navigator::Navigator(const Navigator&) = default;
inline Navigator& Navigator::operator=(const Navigator&) = default;
inline MutationRecord::MutationRecord() = default;
inline MutationRecord::~MutationRecord() = default;
inline MutationRecord::MutationRecord(const MutationRecord&) = default;
inline MutationRecord& MutationRecord::operator=(const MutationRecord&) = default;
inline MutationObserver::MutationObserver() = default;
inline MutationObserver::~MutationObserver() = default;
inline MutationObserver::MutationObserver(const MutationObserver&) = default;
inline MutationObserver& MutationObserver::operator=(const MutationObserver&) = default;
inline ResizeObserverEntry::ResizeObserverEntry() = default;
inline ResizeObserverEntry::~ResizeObserverEntry() = default;
inline ResizeObserverEntry::ResizeObserverEntry(const ResizeObserverEntry&) = default;
inline ResizeObserverEntry& ResizeObserverEntry::operator=(const ResizeObserverEntry&) = default;
inline ResizeObserver::ResizeObserver() = default;
inline ResizeObserver::~ResizeObserver() = default;
inline ResizeObserver::ResizeObserver(const ResizeObserver&) = default;
inline ResizeObserver& ResizeObserver::operator=(const ResizeObserver&) = default;
inline IntersectionObserverEntry::IntersectionObserverEntry() = default;
inline IntersectionObserverEntry::~IntersectionObserverEntry() = default;
inline IntersectionObserverEntry::IntersectionObserverEntry(const IntersectionObserverEntry&) = default;
inline IntersectionObserverEntry& IntersectionObserverEntry::operator=(const IntersectionObserverEntry&) = default;
inline IntersectionObserver::IntersectionObserver() = default;
inline IntersectionObserver::~IntersectionObserver() = default;
inline IntersectionObserver::IntersectionObserver(const IntersectionObserver&) = default;
inline IntersectionObserver& IntersectionObserver::operator=(const IntersectionObserver&) = default;

// Event
inline std::string Event::type() const {
  std::string result;
  keno_Event_type(internal::Access::Raw(*this), internal::SinkTo(&result));
  return result;
}
inline EventTarget Event::target() const {
  return internal::Access::Adopt<EventTarget>(keno_Event_target(internal::Access::Raw(*this)));
}
inline EventTarget Event::currentTarget() const {
  return internal::Access::Adopt<EventTarget>(keno_Event_currentTarget(internal::Access::Raw(*this)));
}
inline bool Event::bubbles() const {
  return keno_Event_bubbles(internal::Access::Raw(*this));
}
inline bool Event::cancelable() const {
  return keno_Event_cancelable(internal::Access::Raw(*this));
}
inline bool Event::defaultPrevented() const {
  return keno_Event_defaultPrevented(internal::Access::Raw(*this));
}
inline int Event::eventPhase() const {
  return keno_Event_eventPhase(internal::Access::Raw(*this));
}
inline bool Event::isTrusted() const {
  return keno_Event_isTrusted(internal::Access::Raw(*this));
}
inline void Event::preventDefault() const {
  keno_Event_preventDefault(internal::Access::Raw(*this));
}
inline void Event::stopPropagation() const {
  keno_Event_stopPropagation(internal::Access::Raw(*this));
}
inline void Event::stopImmediatePropagation() const {
  keno_Event_stopImmediatePropagation(internal::Access::Raw(*this));
}

// MouseEvent
inline double MouseEvent::clientX() const {
  return keno_MouseEvent_clientX(internal::Access::Raw(*this));
}
inline double MouseEvent::clientY() const {
  return keno_MouseEvent_clientY(internal::Access::Raw(*this));
}
inline double MouseEvent::offsetX() const {
  return keno_MouseEvent_offsetX(internal::Access::Raw(*this));
}
inline double MouseEvent::offsetY() const {
  return keno_MouseEvent_offsetY(internal::Access::Raw(*this));
}
inline double MouseEvent::pageX() const {
  return keno_MouseEvent_pageX(internal::Access::Raw(*this));
}
inline double MouseEvent::pageY() const {
  return keno_MouseEvent_pageY(internal::Access::Raw(*this));
}
inline double MouseEvent::screenX() const {
  return keno_MouseEvent_screenX(internal::Access::Raw(*this));
}
inline double MouseEvent::screenY() const {
  return keno_MouseEvent_screenY(internal::Access::Raw(*this));
}
inline int MouseEvent::button() const {
  return keno_MouseEvent_button(internal::Access::Raw(*this));
}
inline unsigned MouseEvent::buttons() const {
  return keno_MouseEvent_buttons(internal::Access::Raw(*this));
}
inline int MouseEvent::detail() const {
  return keno_MouseEvent_detail(internal::Access::Raw(*this));
}
inline bool MouseEvent::ctrlKey() const {
  return keno_MouseEvent_ctrlKey(internal::Access::Raw(*this));
}
inline bool MouseEvent::shiftKey() const {
  return keno_MouseEvent_shiftKey(internal::Access::Raw(*this));
}
inline bool MouseEvent::altKey() const {
  return keno_MouseEvent_altKey(internal::Access::Raw(*this));
}
inline bool MouseEvent::metaKey() const {
  return keno_MouseEvent_metaKey(internal::Access::Raw(*this));
}
inline EventTarget MouseEvent::relatedTarget() const {
  return internal::Access::Adopt<EventTarget>(keno_MouseEvent_relatedTarget(internal::Access::Raw(*this)));
}

// PointerEvent
inline int PointerEvent::pointerId() const {
  return keno_PointerEvent_pointerId(internal::Access::Raw(*this));
}
inline std::string PointerEvent::pointerType() const {
  std::string result;
  keno_PointerEvent_pointerType(internal::Access::Raw(*this), internal::SinkTo(&result));
  return result;
}
inline bool PointerEvent::isPrimary() const {
  return keno_PointerEvent_isPrimary(internal::Access::Raw(*this));
}
inline double PointerEvent::pressure() const {
  return keno_PointerEvent_pressure(internal::Access::Raw(*this));
}
inline double PointerEvent::width() const {
  return keno_PointerEvent_width(internal::Access::Raw(*this));
}
inline double PointerEvent::height() const {
  return keno_PointerEvent_height(internal::Access::Raw(*this));
}
inline int PointerEvent::tiltX() const {
  return keno_PointerEvent_tiltX(internal::Access::Raw(*this));
}
inline int PointerEvent::tiltY() const {
  return keno_PointerEvent_tiltY(internal::Access::Raw(*this));
}
inline int PointerEvent::twist() const {
  return keno_PointerEvent_twist(internal::Access::Raw(*this));
}

// WheelEvent
inline double WheelEvent::deltaX() const {
  return keno_WheelEvent_deltaX(internal::Access::Raw(*this));
}
inline double WheelEvent::deltaY() const {
  return keno_WheelEvent_deltaY(internal::Access::Raw(*this));
}
inline double WheelEvent::deltaZ() const {
  return keno_WheelEvent_deltaZ(internal::Access::Raw(*this));
}
inline unsigned WheelEvent::deltaMode() const {
  return keno_WheelEvent_deltaMode(internal::Access::Raw(*this));
}

// FocusEvent
inline EventTarget FocusEvent::relatedTarget() const {
  return internal::Access::Adopt<EventTarget>(keno_FocusEvent_relatedTarget(internal::Access::Raw(*this)));
}

// SubmitEvent
inline Element SubmitEvent::submitter() const {
  return internal::Access::Adopt<Element>(keno_SubmitEvent_submitter(internal::Access::Raw(*this)));
}

// MediaQueryListEvent
inline bool MediaQueryListEvent::matches() const {
  return keno_MediaQueryListEvent_matches(internal::Access::Raw(*this));
}
inline std::string MediaQueryListEvent::media() const {
  std::string result;
  keno_MediaQueryListEvent_media(internal::Access::Raw(*this), internal::SinkTo(&result));
  return result;
}

// KeyboardEvent
inline std::string KeyboardEvent::key() const {
  std::string result;
  keno_KeyboardEvent_key(internal::Access::Raw(*this), internal::SinkTo(&result));
  return result;
}
inline std::string KeyboardEvent::code() const {
  std::string result;
  keno_KeyboardEvent_code(internal::Access::Raw(*this), internal::SinkTo(&result));
  return result;
}
inline bool KeyboardEvent::repeat() const {
  return keno_KeyboardEvent_repeat(internal::Access::Raw(*this));
}
inline bool KeyboardEvent::isComposing() const {
  return keno_KeyboardEvent_isComposing(internal::Access::Raw(*this));
}
inline bool KeyboardEvent::ctrlKey() const {
  return keno_KeyboardEvent_ctrlKey(internal::Access::Raw(*this));
}
inline bool KeyboardEvent::shiftKey() const {
  return keno_KeyboardEvent_shiftKey(internal::Access::Raw(*this));
}
inline bool KeyboardEvent::altKey() const {
  return keno_KeyboardEvent_altKey(internal::Access::Raw(*this));
}
inline bool KeyboardEvent::metaKey() const {
  return keno_KeyboardEvent_metaKey(internal::Access::Raw(*this));
}

// InputEvent
inline std::string InputEvent::data() const {
  std::string result;
  keno_InputEvent_data(internal::Access::Raw(*this), internal::SinkTo(&result));
  return result;
}
inline std::string InputEvent::inputType() const {
  std::string result;
  keno_InputEvent_inputType(internal::Access::Raw(*this), internal::SinkTo(&result));
  return result;
}
inline bool InputEvent::isComposing() const {
  return keno_InputEvent_isComposing(internal::Access::Raw(*this));
}

// DragEvent
inline DataTransfer DragEvent::dataTransfer() const {
  return internal::Access::Adopt<DataTransfer>(keno_DragEvent_dataTransfer(internal::Access::Raw(*this)));
}

// ClipboardEvent
inline DataTransfer ClipboardEvent::clipboardData() const {
  return internal::Access::Adopt<DataTransfer>(keno_ClipboardEvent_clipboardData(internal::Access::Raw(*this)));
}

// ToggleEvent
inline std::string ToggleEvent::oldState() const {
  std::string result;
  keno_ToggleEvent_oldState(internal::Access::Raw(*this), internal::SinkTo(&result));
  return result;
}
inline std::string ToggleEvent::newState() const {
  std::string result;
  keno_ToggleEvent_newState(internal::Access::Raw(*this), internal::SinkTo(&result));
  return result;
}

// AnimationEvent
inline std::string AnimationEvent::animationName() const {
  std::string result;
  keno_AnimationEvent_animationName(internal::Access::Raw(*this), internal::SinkTo(&result));
  return result;
}
inline double AnimationEvent::elapsedTime() const {
  return keno_AnimationEvent_elapsedTime(internal::Access::Raw(*this));
}
inline std::string AnimationEvent::pseudoElement() const {
  std::string result;
  keno_AnimationEvent_pseudoElement(internal::Access::Raw(*this), internal::SinkTo(&result));
  return result;
}

// TransitionEvent
inline std::string TransitionEvent::propertyName() const {
  std::string result;
  keno_TransitionEvent_propertyName(internal::Access::Raw(*this), internal::SinkTo(&result));
  return result;
}
inline double TransitionEvent::elapsedTime() const {
  return keno_TransitionEvent_elapsedTime(internal::Access::Raw(*this));
}
inline std::string TransitionEvent::pseudoElement() const {
  std::string result;
  keno_TransitionEvent_pseudoElement(internal::Access::Raw(*this), internal::SinkTo(&result));
  return result;
}

// EventTarget
inline bool EventTarget::dispatchEvent(const Event& event) const {
  return keno_EventTarget_dispatchEvent(internal::Access::Raw(*this), internal::Access::Raw(event));
}

// Node
inline unsigned short Node::nodeType() const {
  return keno_Node_nodeType(internal::Access::Raw(*this));
}
inline std::string Node::nodeName() const {
  std::string result;
  keno_Node_nodeName(internal::Access::Raw(*this), internal::SinkTo(&result));
  return result;
}
inline std::string Node::textContent() const {
  std::string result;
  keno_Node_textContent(internal::Access::Raw(*this), internal::SinkTo(&result));
  return result;
}
inline void Node::setTextContent(std::string_view text) const {
  keno_Node_setTextContent(internal::Access::Raw(*this), internal::ToC(text));
}
inline Node Node::parentNode() const {
  return internal::Access::Adopt<Node>(keno_Node_parentNode(internal::Access::Raw(*this)));
}
inline Element Node::parentElement() const {
  return internal::Access::Adopt<Element>(keno_Node_parentElement(internal::Access::Raw(*this)));
}
inline Document Node::ownerDocument() const {
  return internal::Access::Adopt<Document>(keno_Node_ownerDocument(internal::Access::Raw(*this)));
}
inline std::vector<Node> Node::childNodes() const {
  std::vector<Node> result;
  keno_Node_childNodes(internal::Access::Raw(*this), internal::SinkTo(&result));
  return result;
}
inline Node Node::firstChild() const {
  return internal::Access::Adopt<Node>(keno_Node_firstChild(internal::Access::Raw(*this)));
}
inline Node Node::lastChild() const {
  return internal::Access::Adopt<Node>(keno_Node_lastChild(internal::Access::Raw(*this)));
}
inline Node Node::previousSibling() const {
  return internal::Access::Adopt<Node>(keno_Node_previousSibling(internal::Access::Raw(*this)));
}
inline Node Node::nextSibling() const {
  return internal::Access::Adopt<Node>(keno_Node_nextSibling(internal::Access::Raw(*this)));
}
inline bool Node::hasChildNodes() const {
  return keno_Node_hasChildNodes(internal::Access::Raw(*this));
}
inline bool Node::isConnected() const {
  return keno_Node_isConnected(internal::Access::Raw(*this));
}
inline bool Node::contains(const Node& other) const {
  return keno_Node_contains(internal::Access::Raw(*this), internal::Access::Raw(other));
}
inline Node Node::appendChild(const Node& child) const {
  return internal::Access::Adopt<Node>(keno_Node_appendChild(internal::Access::Raw(*this), internal::Access::Raw(child)));
}
inline Node Node::insertBefore(const Node& node, const Node& child) const {
  return internal::Access::Adopt<Node>(keno_Node_insertBefore(internal::Access::Raw(*this), internal::Access::Raw(node), internal::Access::Raw(child)));
}
inline Node Node::removeChild(const Node& child) const {
  return internal::Access::Adopt<Node>(keno_Node_removeChild(internal::Access::Raw(*this), internal::Access::Raw(child)));
}
inline Node Node::replaceChild(const Node& node, const Node& child) const {
  return internal::Access::Adopt<Node>(keno_Node_replaceChild(internal::Access::Raw(*this), internal::Access::Raw(node), internal::Access::Raw(child)));
}
inline Node Node::cloneNode(bool deep) const {
  return internal::Access::Adopt<Node>(keno_Node_cloneNode(internal::Access::Raw(*this), deep));
}

// ParentNode
template <typename Self>
inline std::vector<Element> ParentNode<Self>::children() const {
  std::vector<Element> result;
  keno_ParentNode_children(internal::Access::Raw(static_cast<const Self&>(*this)), internal::SinkTo(&result));
  return result;
}
template <typename Self>
inline Element ParentNode<Self>::firstElementChild() const {
  return internal::Access::Adopt<Element>(keno_ParentNode_firstElementChild(internal::Access::Raw(static_cast<const Self&>(*this))));
}
template <typename Self>
inline Element ParentNode<Self>::lastElementChild() const {
  return internal::Access::Adopt<Element>(keno_ParentNode_lastElementChild(internal::Access::Raw(static_cast<const Self&>(*this))));
}
template <typename Self>
inline unsigned ParentNode<Self>::childElementCount() const {
  return keno_ParentNode_childElementCount(internal::Access::Raw(static_cast<const Self&>(*this)));
}
template <typename Self>
inline Element ParentNode<Self>::querySelector(std::string_view selectors) const {
  return internal::Access::Adopt<Element>(keno_ParentNode_querySelector(internal::Access::Raw(static_cast<const Self&>(*this)), internal::ToC(selectors)));
}
template <typename Self>
inline std::vector<Element> ParentNode<Self>::querySelectorAll(std::string_view selectors) const {
  std::vector<Element> result;
  keno_ParentNode_querySelectorAll(internal::Access::Raw(static_cast<const Self&>(*this)), internal::ToC(selectors), internal::SinkTo(&result));
  return result;
}
template <typename Self>
inline bool ParentNode<Self>::appendItems(const std::vector<NodeOrString>& items) const {
  auto c_items = internal::ToCList(items);
  return keno_ParentNode_appendItems(internal::Access::Raw(static_cast<const Self&>(*this)), c_items.data(), c_items.size());
}
template <typename Self>
inline bool ParentNode<Self>::prependItems(const std::vector<NodeOrString>& items) const {
  auto c_items = internal::ToCList(items);
  return keno_ParentNode_prependItems(internal::Access::Raw(static_cast<const Self&>(*this)), c_items.data(), c_items.size());
}
template <typename Self>
inline bool ParentNode<Self>::replaceChildrenItems(const std::vector<NodeOrString>& items) const {
  auto c_items = internal::ToCList(items);
  return keno_ParentNode_replaceChildrenItems(internal::Access::Raw(static_cast<const Self&>(*this)), c_items.data(), c_items.size());
}

// ChildNode
template <typename Self>
inline void ChildNode<Self>::remove() const {
  keno_ChildNode_remove(internal::Access::Raw(static_cast<const Self&>(*this)));
}
template <typename Self>
inline bool ChildNode<Self>::beforeItems(const std::vector<NodeOrString>& items) const {
  auto c_items = internal::ToCList(items);
  return keno_ChildNode_beforeItems(internal::Access::Raw(static_cast<const Self&>(*this)), c_items.data(), c_items.size());
}
template <typename Self>
inline bool ChildNode<Self>::afterItems(const std::vector<NodeOrString>& items) const {
  auto c_items = internal::ToCList(items);
  return keno_ChildNode_afterItems(internal::Access::Raw(static_cast<const Self&>(*this)), c_items.data(), c_items.size());
}
template <typename Self>
inline bool ChildNode<Self>::replaceWithItems(const std::vector<NodeOrString>& items) const {
  auto c_items = internal::ToCList(items);
  return keno_ChildNode_replaceWithItems(internal::Access::Raw(static_cast<const Self&>(*this)), c_items.data(), c_items.size());
}

// NonDocumentTypeChildNode
template <typename Self>
inline Element NonDocumentTypeChildNode<Self>::previousElementSibling() const {
  return internal::Access::Adopt<Element>(keno_NonDocumentTypeChildNode_previousElementSibling(internal::Access::Raw(static_cast<const Self&>(*this))));
}
template <typename Self>
inline Element NonDocumentTypeChildNode<Self>::nextElementSibling() const {
  return internal::Access::Adopt<Element>(keno_NonDocumentTypeChildNode_nextElementSibling(internal::Access::Raw(static_cast<const Self&>(*this))));
}

// NonElementParentNode
template <typename Self>
inline Element NonElementParentNode<Self>::getElementById(std::string_view id) const {
  return internal::Access::Adopt<Element>(keno_NonElementParentNode_getElementById(internal::Access::Raw(static_cast<const Self&>(*this)), internal::ToC(id)));
}

// CharacterData
inline std::string CharacterData::data() const {
  std::string result;
  keno_CharacterData_data(internal::Access::Raw(*this), internal::SinkTo(&result));
  return result;
}
inline void CharacterData::setData(std::string_view data) const {
  keno_CharacterData_setData(internal::Access::Raw(*this), internal::ToC(data));
}
inline unsigned CharacterData::length() const {
  return keno_CharacterData_length(internal::Access::Raw(*this));
}

// CSSStyleDeclaration
inline std::string CSSStyleDeclaration::getPropertyValue(std::string_view property) const {
  std::string result;
  keno_CSSStyleDeclaration_getPropertyValue(internal::Access::Raw(*this), internal::ToC(property), internal::SinkTo(&result));
  return result;
}
inline bool CSSStyleDeclaration::setProperty(std::string_view property, std::string_view value, std::string_view priority) const {
  return keno_CSSStyleDeclaration_setProperty(internal::Access::Raw(*this), internal::ToC(property), internal::ToC(value), internal::ToC(priority));
}
inline std::string CSSStyleDeclaration::removeProperty(std::string_view property) const {
  std::string result;
  keno_CSSStyleDeclaration_removeProperty(internal::Access::Raw(*this), internal::ToC(property), internal::SinkTo(&result));
  return result;
}
inline std::string CSSStyleDeclaration::getPropertyPriority(std::string_view property) const {
  std::string result;
  keno_CSSStyleDeclaration_getPropertyPriority(internal::Access::Raw(*this), internal::ToC(property), internal::SinkTo(&result));
  return result;
}
inline unsigned CSSStyleDeclaration::length() const {
  return keno_CSSStyleDeclaration_length(internal::Access::Raw(*this));
}
inline std::string CSSStyleDeclaration::item(unsigned index) const {
  std::string result;
  keno_CSSStyleDeclaration_item(internal::Access::Raw(*this), index, internal::SinkTo(&result));
  return result;
}
inline std::string CSSStyleDeclaration::cssText() const {
  std::string result;
  keno_CSSStyleDeclaration_cssText(internal::Access::Raw(*this), internal::SinkTo(&result));
  return result;
}
inline bool CSSStyleDeclaration::setCssText(std::string_view cssText) const {
  return keno_CSSStyleDeclaration_setCssText(internal::Access::Raw(*this), internal::ToC(cssText));
}

// DOMTokenList
inline unsigned DOMTokenList::length() const {
  return keno_DOMTokenList_length(internal::Access::Raw(element_));
}
inline std::string DOMTokenList::item(unsigned index) const {
  std::string result;
  keno_DOMTokenList_item(internal::Access::Raw(element_), index, internal::SinkTo(&result));
  return result;
}
inline bool DOMTokenList::contains(std::string_view token) const {
  return keno_DOMTokenList_contains(internal::Access::Raw(element_), internal::ToC(token));
}
inline bool DOMTokenList::toggle(std::string_view token, std::optional<bool> force) const {
  return keno_DOMTokenList_toggle(internal::Access::Raw(element_), internal::ToC(token), internal::ToC(force));
}
inline bool DOMTokenList::replace(std::string_view token, std::string_view newToken) const {
  return keno_DOMTokenList_replace(internal::Access::Raw(element_), internal::ToC(token), internal::ToC(newToken));
}
inline std::string DOMTokenList::value() const {
  std::string result;
  keno_DOMTokenList_value(internal::Access::Raw(element_), internal::SinkTo(&result));
  return result;
}
inline void DOMTokenList::setValue(std::string_view value) const {
  keno_DOMTokenList_setValue(internal::Access::Raw(element_), internal::ToC(value));
}
inline bool DOMTokenList::addTokens(const std::vector<std::string_view>& tokens) const {
  auto c_tokens = internal::ToCList(tokens);
  return keno_DOMTokenList_addTokens(internal::Access::Raw(element_), c_tokens.data(), c_tokens.size());
}
inline bool DOMTokenList::removeTokens(const std::vector<std::string_view>& tokens) const {
  auto c_tokens = internal::ToCList(tokens);
  return keno_DOMTokenList_removeTokens(internal::Access::Raw(element_), c_tokens.data(), c_tokens.size());
}

// DOMStringMap
inline bool DOMStringMap::has(std::string_view name) const {
  return keno_DOMStringMap_has(internal::Access::Raw(element_), internal::ToC(name));
}
inline std::string DOMStringMap::get(std::string_view name) const {
  std::string result;
  keno_DOMStringMap_get(internal::Access::Raw(element_), internal::ToC(name), internal::SinkTo(&result));
  return result;
}
inline bool DOMStringMap::set(std::string_view name, std::string_view value) const {
  return keno_DOMStringMap_set(internal::Access::Raw(element_), internal::ToC(name), internal::ToC(value));
}
inline void DOMStringMap::remove(std::string_view name) const {
  keno_DOMStringMap_remove(internal::Access::Raw(element_), internal::ToC(name));
}
inline std::vector<std::string> DOMStringMap::keys() const {
  std::vector<std::string> result;
  keno_DOMStringMap_keys(internal::Access::Raw(element_), internal::SinkTo(&result));
  return result;
}

// CSSRule
inline int CSSRule::type() const {
  return keno_CSSRule_type(internal::Access::Raw(*this));
}
inline std::string CSSRule::cssText() const {
  std::string result;
  keno_CSSRule_cssText(internal::Access::Raw(*this), internal::SinkTo(&result));
  return result;
}
inline CSSRule CSSRule::parentRule() const {
  return internal::Access::Adopt<CSSRule>(keno_CSSRule_parentRule(internal::Access::Raw(*this)));
}
inline CSSStyleSheet CSSRule::parentStyleSheet() const {
  return internal::Access::Adopt<CSSStyleSheet>(keno_CSSRule_parentStyleSheet(internal::Access::Raw(*this)));
}
inline std::vector<CSSRule> CSSRule::cssRules() const {
  std::vector<CSSRule> result;
  keno_CSSRule_cssRules(internal::Access::Raw(*this), internal::SinkTo(&result));
  return result;
}

// CSSStyleRule
inline std::string CSSStyleRule::selectorText() const {
  std::string result;
  keno_CSSStyleRule_selectorText(internal::Access::Raw(*this), internal::SinkTo(&result));
  return result;
}
inline void CSSStyleRule::setSelectorText(std::string_view selector) const {
  keno_CSSStyleRule_setSelectorText(internal::Access::Raw(*this), internal::ToC(selector));
}
inline CSSStyleDeclaration CSSStyleRule::style() const {
  return internal::Access::Adopt<CSSStyleDeclaration>(keno_CSSStyleRule_style(internal::Access::Raw(*this)));
}

// CSSStyleSheet
inline std::vector<CSSRule> CSSStyleSheet::cssRules() const {
  std::vector<CSSRule> result;
  keno_CSSStyleSheet_cssRules(internal::Access::Raw(*this), internal::SinkTo(&result));
  return result;
}
inline bool CSSStyleSheet::insertRule(std::string_view rule, unsigned index) const {
  return keno_CSSStyleSheet_insertRule(internal::Access::Raw(*this), internal::ToC(rule), index);
}
inline bool CSSStyleSheet::deleteRule(unsigned index) const {
  return keno_CSSStyleSheet_deleteRule(internal::Access::Raw(*this), index);
}
inline bool CSSStyleSheet::replaceSync(std::string_view cssText) const {
  return keno_CSSStyleSheet_replaceSync(internal::Access::Raw(*this), internal::ToC(cssText));
}
inline bool CSSStyleSheet::disabled() const {
  return keno_CSSStyleSheet_disabled(internal::Access::Raw(*this));
}
inline void CSSStyleSheet::setDisabled(bool disabled) const {
  keno_CSSStyleSheet_setDisabled(internal::Access::Raw(*this), disabled);
}
inline Node CSSStyleSheet::ownerNode() const {
  return internal::Access::Adopt<Node>(keno_CSSStyleSheet_ownerNode(internal::Access::Raw(*this)));
}

// Element
inline std::string Element::tagName() const {
  std::string result;
  keno_Element_tagName(internal::Access::Raw(*this), internal::SinkTo(&result));
  return result;
}
inline std::string Element::id() const {
  std::string result;
  keno_Element_id(internal::Access::Raw(*this), internal::SinkTo(&result));
  return result;
}
inline void Element::setId(std::string_view id) const {
  keno_Element_setId(internal::Access::Raw(*this), internal::ToC(id));
}
inline std::string Element::className() const {
  std::string result;
  keno_Element_className(internal::Access::Raw(*this), internal::SinkTo(&result));
  return result;
}
inline void Element::setClassName(std::string_view className) const {
  keno_Element_setClassName(internal::Access::Raw(*this), internal::ToC(className));
}
inline CSSStyleDeclaration Element::style() const {
  return internal::Access::Adopt<CSSStyleDeclaration>(keno_Element_style(internal::Access::Raw(*this)));
}
inline std::string Element::getAttribute(std::string_view name) const {
  std::string result;
  keno_Element_getAttribute(internal::Access::Raw(*this), internal::ToC(name), internal::SinkTo(&result));
  return result;
}
inline bool Element::hasAttribute(std::string_view name) const {
  return keno_Element_hasAttribute(internal::Access::Raw(*this), internal::ToC(name));
}
inline std::vector<std::string> Element::getAttributeNames() const {
  std::vector<std::string> result;
  keno_Element_getAttributeNames(internal::Access::Raw(*this), internal::SinkTo(&result));
  return result;
}
inline bool Element::setAttribute(std::string_view name, std::string_view value) const {
  return keno_Element_setAttribute(internal::Access::Raw(*this), internal::ToC(name), internal::ToC(value));
}
inline void Element::removeAttribute(std::string_view name) const {
  keno_Element_removeAttribute(internal::Access::Raw(*this), internal::ToC(name));
}
inline bool Element::toggleAttribute(std::string_view name, std::optional<bool> force) const {
  return keno_Element_toggleAttribute(internal::Access::Raw(*this), internal::ToC(name), internal::ToC(force));
}
inline bool Element::matches(std::string_view selectors) const {
  return keno_Element_matches(internal::Access::Raw(*this), internal::ToC(selectors));
}
inline Element Element::closest(std::string_view selectors) const {
  return internal::Access::Adopt<Element>(keno_Element_closest(internal::Access::Raw(*this), internal::ToC(selectors)));
}
inline std::string Element::innerHTML() const {
  std::string result;
  keno_Element_innerHTML(internal::Access::Raw(*this), internal::SinkTo(&result));
  return result;
}
inline bool Element::setInnerHTML(std::string_view html) const {
  return keno_Element_setInnerHTML(internal::Access::Raw(*this), internal::ToC(html));
}
inline std::string Element::outerHTML() const {
  std::string result;
  keno_Element_outerHTML(internal::Access::Raw(*this), internal::SinkTo(&result));
  return result;
}
inline void Element::focus(const FocusOptions& options) const {
  internal::CFocusOptions c_options(options);
  keno_Element_focus(internal::Access::Raw(*this), &c_options.value);
}
inline void Element::blur() const {
  keno_Element_blur(internal::Access::Raw(*this));
}
inline void Element::click() const {
  keno_Element_click(internal::Access::Raw(*this));
}
inline int Element::tabIndex() const {
  return keno_Element_tabIndex(internal::Access::Raw(*this));
}
inline void Element::setTabIndex(int index) const {
  keno_Element_setTabIndex(internal::Access::Raw(*this), index);
}
inline bool Element::hidden() const {
  return keno_Element_hidden(internal::Access::Raw(*this));
}
inline void Element::setHidden(bool hidden) const {
  keno_Element_setHidden(internal::Access::Raw(*this), hidden);
}
inline std::string Element::innerText() const {
  std::string result;
  keno_Element_innerText(internal::Access::Raw(*this), internal::SinkTo(&result));
  return result;
}
inline void Element::setInnerText(std::string_view text) const {
  keno_Element_setInnerText(internal::Access::Raw(*this), internal::ToC(text));
}
inline bool Element::setPointerCapture(int pointerId) const {
  return keno_Element_setPointerCapture(internal::Access::Raw(*this), pointerId);
}
inline bool Element::releasePointerCapture(int pointerId) const {
  return keno_Element_releasePointerCapture(internal::Access::Raw(*this), pointerId);
}
inline bool Element::hasPointerCapture(int pointerId) const {
  return keno_Element_hasPointerCapture(internal::Access::Raw(*this), pointerId);
}
inline DOMRect Element::getBoundingClientRect() const {
  return internal::FromC(keno_Element_getBoundingClientRect(internal::Access::Raw(*this)));
}
inline std::vector<DOMRect> Element::getClientRects() const {
  std::vector<DOMRect> result;
  keno_Element_getClientRects(internal::Access::Raw(*this), internal::SinkTo(&result));
  return result;
}
inline int Element::clientLeft() const {
  return keno_Element_clientLeft(internal::Access::Raw(*this));
}
inline int Element::clientTop() const {
  return keno_Element_clientTop(internal::Access::Raw(*this));
}
inline int Element::clientWidth() const {
  return keno_Element_clientWidth(internal::Access::Raw(*this));
}
inline int Element::clientHeight() const {
  return keno_Element_clientHeight(internal::Access::Raw(*this));
}
inline int Element::offsetLeft() const {
  return keno_Element_offsetLeft(internal::Access::Raw(*this));
}
inline int Element::offsetTop() const {
  return keno_Element_offsetTop(internal::Access::Raw(*this));
}
inline int Element::offsetWidth() const {
  return keno_Element_offsetWidth(internal::Access::Raw(*this));
}
inline int Element::offsetHeight() const {
  return keno_Element_offsetHeight(internal::Access::Raw(*this));
}
inline Element Element::offsetParent() const {
  return internal::Access::Adopt<Element>(keno_Element_offsetParent(internal::Access::Raw(*this)));
}
inline int Element::scrollWidth() const {
  return keno_Element_scrollWidth(internal::Access::Raw(*this));
}
inline int Element::scrollHeight() const {
  return keno_Element_scrollHeight(internal::Access::Raw(*this));
}
inline double Element::scrollLeft() const {
  return keno_Element_scrollLeft(internal::Access::Raw(*this));
}
inline double Element::scrollTop() const {
  return keno_Element_scrollTop(internal::Access::Raw(*this));
}
inline void Element::setScrollLeft(double left) const {
  keno_Element_setScrollLeft(internal::Access::Raw(*this), left);
}
inline void Element::setScrollTop(double top) const {
  keno_Element_setScrollTop(internal::Access::Raw(*this), top);
}
inline bool Element::scrollTo(double x, double y) const {
  return keno_Element_scrollTo(internal::Access::Raw(*this), x, y);
}
inline bool Element::scrollTo(const ScrollToOptions& options) const {
  internal::CScrollToOptions c_options(options);
  return keno_Element_scrollTo_options(internal::Access::Raw(*this), &c_options.value);
}
inline bool Element::scrollBy(double x, double y) const {
  return keno_Element_scrollBy(internal::Access::Raw(*this), x, y);
}
inline bool Element::scrollBy(const ScrollToOptions& options) const {
  internal::CScrollToOptions c_options(options);
  return keno_Element_scrollBy_options(internal::Access::Raw(*this), &c_options.value);
}
inline bool Element::scrollIntoView(bool alignToTop) const {
  return keno_Element_scrollIntoView(internal::Access::Raw(*this), alignToTop);
}
inline bool Element::scrollIntoView(const ScrollIntoViewOptions& options) const {
  internal::CScrollIntoViewOptions c_options(options);
  return keno_Element_scrollIntoView_options(internal::Access::Raw(*this), &c_options.value);
}
inline ShadowRoot Element::attachShadow(const ShadowRootInit& options) const {
  internal::CShadowRootInit c_options(options);
  return internal::Access::Adopt<ShadowRoot>(keno_Element_attachShadow(internal::Access::Raw(*this), &c_options.value));
}
inline ShadowRoot Element::shadowRoot() const {
  return internal::Access::Adopt<ShadowRoot>(keno_Element_shadowRoot(internal::Access::Raw(*this)));
}
inline std::string Element::slot() const {
  std::string result;
  keno_Element_slot(internal::Access::Raw(*this), internal::SinkTo(&result));
  return result;
}
inline void Element::setSlot(std::string_view name) const {
  keno_Element_setSlot(internal::Access::Raw(*this), internal::ToC(name));
}
inline HTMLSlotElement Element::assignedSlot() const {
  return internal::Access::Adopt<HTMLSlotElement>(keno_Element_assignedSlot(internal::Access::Raw(*this)));
}
inline std::vector<Animation> Element::getAnimations(bool subtree) const {
  std::vector<Animation> result;
  keno_Element_getAnimations(internal::Access::Raw(*this), subtree, internal::SinkTo(&result));
  return result;
}
inline std::string Element::popover() const {
  std::string result;
  keno_Element_popover(internal::Access::Raw(*this), internal::SinkTo(&result));
  return result;
}
inline void Element::setPopover(std::string_view popover) const {
  keno_Element_setPopover(internal::Access::Raw(*this), internal::ToC(popover));
}
inline bool Element::showPopover() const {
  return keno_Element_showPopover(internal::Access::Raw(*this));
}
inline bool Element::showPopover(const Element& source) const {
  return keno_Element_showPopover_source(internal::Access::Raw(*this), internal::Access::Raw(source));
}
inline bool Element::hidePopover() const {
  return keno_Element_hidePopover(internal::Access::Raw(*this));
}
inline bool Element::togglePopover(std::optional<bool> force) const {
  return keno_Element_togglePopover(internal::Access::Raw(*this), internal::ToC(force));
}

// DocumentOrShadowRoot
template <typename Self>
inline Element DocumentOrShadowRoot<Self>::activeElement() const {
  return internal::Access::Adopt<Element>(keno_DocumentOrShadowRoot_activeElement(internal::Access::Raw(static_cast<const Self&>(*this))));
}
template <typename Self>
inline Element DocumentOrShadowRoot<Self>::elementFromPoint(double x, double y) const {
  return internal::Access::Adopt<Element>(keno_DocumentOrShadowRoot_elementFromPoint(internal::Access::Raw(static_cast<const Self&>(*this)), x, y));
}
template <typename Self>
inline std::vector<Element> DocumentOrShadowRoot<Self>::elementsFromPoint(double x, double y) const {
  std::vector<Element> result;
  keno_DocumentOrShadowRoot_elementsFromPoint(internal::Access::Raw(static_cast<const Self&>(*this)), x, y, internal::SinkTo(&result));
  return result;
}
template <typename Self>
inline std::vector<CSSStyleSheet> DocumentOrShadowRoot<Self>::styleSheets() const {
  std::vector<CSSStyleSheet> result;
  keno_DocumentOrShadowRoot_styleSheets(internal::Access::Raw(static_cast<const Self&>(*this)), internal::SinkTo(&result));
  return result;
}
template <typename Self>
inline std::vector<CSSStyleSheet> DocumentOrShadowRoot<Self>::adoptedStyleSheets() const {
  std::vector<CSSStyleSheet> result;
  keno_DocumentOrShadowRoot_adoptedStyleSheets(internal::Access::Raw(static_cast<const Self&>(*this)), internal::SinkTo(&result));
  return result;
}
template <typename Self>
inline bool DocumentOrShadowRoot<Self>::setAdoptedStyleSheets(const std::vector<CSSStyleSheet>& sheets) const {
  auto c_sheets = internal::ToCList(sheets);
  return keno_DocumentOrShadowRoot_setAdoptedStyleSheets(internal::Access::Raw(static_cast<const Self&>(*this)), c_sheets.data(), c_sheets.size());
}

// Document
inline Element Document::createElement(std::string_view localName) const {
  return internal::Access::Adopt<Element>(keno_Document_createElement(internal::Access::Raw(*this), internal::ToC(localName)));
}
inline Text Document::createTextNode(std::string_view data) const {
  return internal::Access::Adopt<Text>(keno_Document_createTextNode(internal::Access::Raw(*this), internal::ToC(data)));
}
inline DocumentFragment Document::createDocumentFragment() const {
  return internal::Access::Adopt<DocumentFragment>(keno_Document_createDocumentFragment(internal::Access::Raw(*this)));
}
inline Element Document::documentElement() const {
  return internal::Access::Adopt<Element>(keno_Document_documentElement(internal::Access::Raw(*this)));
}
inline Element Document::head() const {
  return internal::Access::Adopt<Element>(keno_Document_head(internal::Access::Raw(*this)));
}
inline Element Document::body() const {
  return internal::Access::Adopt<Element>(keno_Document_body(internal::Access::Raw(*this)));
}
inline std::string Document::title() const {
  std::string result;
  keno_Document_title(internal::Access::Raw(*this), internal::SinkTo(&result));
  return result;
}
inline void Document::setTitle(std::string_view title) const {
  keno_Document_setTitle(internal::Access::Raw(*this), internal::ToC(title));
}
inline Window Document::defaultView() const {
  return internal::Access::Adopt<Window>(keno_Document_defaultView(internal::Access::Raw(*this)));
}
inline bool Document::hasFocus() const {
  return keno_Document_hasFocus(internal::Access::Raw(*this));
}
inline Range Document::createRange() const {
  return internal::Access::Adopt<Range>(keno_Document_createRange(internal::Access::Raw(*this)));
}
inline Selection Document::getSelection() const {
  return internal::Access::Adopt<Selection>(keno_Document_getSelection(internal::Access::Raw(*this)));
}

// ShadowRoot
inline Element ShadowRoot::host() const {
  return internal::Access::Adopt<Element>(keno_ShadowRoot_host(internal::Access::Raw(*this)));
}
inline std::string ShadowRoot::mode() const {
  std::string result;
  keno_ShadowRoot_mode(internal::Access::Raw(*this), internal::SinkTo(&result));
  return result;
}
inline bool ShadowRoot::delegatesFocus() const {
  return keno_ShadowRoot_delegatesFocus(internal::Access::Raw(*this));
}
inline std::string ShadowRoot::slotAssignment() const {
  std::string result;
  keno_ShadowRoot_slotAssignment(internal::Access::Raw(*this), internal::SinkTo(&result));
  return result;
}
inline std::string ShadowRoot::innerHTML() const {
  std::string result;
  keno_ShadowRoot_innerHTML(internal::Access::Raw(*this), internal::SinkTo(&result));
  return result;
}
inline bool ShadowRoot::setInnerHTML(std::string_view html) const {
  return keno_ShadowRoot_setInnerHTML(internal::Access::Raw(*this), internal::ToC(html));
}

// HTMLTemplateElement
inline DocumentFragment HTMLTemplateElement::content() const {
  return internal::Access::Adopt<DocumentFragment>(keno_HTMLTemplateElement_content(internal::Access::Raw(*this)));
}

// HTMLSlotElement
inline std::string HTMLSlotElement::name() const {
  std::string result;
  keno_HTMLSlotElement_name(internal::Access::Raw(*this), internal::SinkTo(&result));
  return result;
}
inline void HTMLSlotElement::setName(std::string_view name) const {
  keno_HTMLSlotElement_setName(internal::Access::Raw(*this), internal::ToC(name));
}
inline std::vector<Node> HTMLSlotElement::assignedNodes(bool flatten) const {
  std::vector<Node> result;
  keno_HTMLSlotElement_assignedNodes(internal::Access::Raw(*this), flatten, internal::SinkTo(&result));
  return result;
}
inline std::vector<Element> HTMLSlotElement::assignedElements(bool flatten) const {
  std::vector<Element> result;
  keno_HTMLSlotElement_assignedElements(internal::Access::Raw(*this), flatten, internal::SinkTo(&result));
  return result;
}
inline bool HTMLSlotElement::assign(const std::vector<Node>& nodes) const {
  auto c_nodes = internal::ToCList(nodes);
  return keno_HTMLSlotElement_assign(internal::Access::Raw(*this), c_nodes.data(), c_nodes.size());
}

// HTMLDialogElement
inline bool HTMLDialogElement::open() const {
  return keno_HTMLDialogElement_open(internal::Access::Raw(*this));
}
inline bool HTMLDialogElement::show() const {
  return keno_HTMLDialogElement_show(internal::Access::Raw(*this));
}
inline bool HTMLDialogElement::showModal() const {
  return keno_HTMLDialogElement_showModal(internal::Access::Raw(*this));
}
inline void HTMLDialogElement::close() const {
  keno_HTMLDialogElement_close(internal::Access::Raw(*this));
}
inline void HTMLDialogElement::close(std::string_view returnValue) const {
  keno_HTMLDialogElement_close_returnValue(internal::Access::Raw(*this), internal::ToC(returnValue));
}
inline void HTMLDialogElement::requestClose() const {
  keno_HTMLDialogElement_requestClose(internal::Access::Raw(*this));
}
inline std::string HTMLDialogElement::returnValue() const {
  std::string result;
  keno_HTMLDialogElement_returnValue(internal::Access::Raw(*this), internal::SinkTo(&result));
  return result;
}
inline void HTMLDialogElement::setReturnValue(std::string_view value) const {
  keno_HTMLDialogElement_setReturnValue(internal::Access::Raw(*this), internal::ToC(value));
}
inline std::string HTMLDialogElement::closedBy() const {
  std::string result;
  keno_HTMLDialogElement_closedBy(internal::Access::Raw(*this), internal::SinkTo(&result));
  return result;
}
inline void HTMLDialogElement::setClosedBy(std::string_view closedBy) const {
  keno_HTMLDialogElement_setClosedBy(internal::Access::Raw(*this), internal::ToC(closedBy));
}

// Animation
inline std::string Animation::id() const {
  std::string result;
  keno_Animation_id(internal::Access::Raw(*this), internal::SinkTo(&result));
  return result;
}
inline void Animation::setId(std::string_view id) const {
  keno_Animation_setId(internal::Access::Raw(*this), internal::ToC(id));
}
inline std::string Animation::playState() const {
  std::string result;
  keno_Animation_playState(internal::Access::Raw(*this), internal::SinkTo(&result));
  return result;
}
inline bool Animation::pending() const {
  return keno_Animation_pending(internal::Access::Raw(*this));
}
inline std::optional<double> Animation::currentTime() const {
  double result = 0;
  return keno_Animation_currentTime(internal::Access::Raw(*this), &result) ? std::optional<double>(result) : std::nullopt;
}
inline bool Animation::setCurrentTime(double time) const {
  return keno_Animation_setCurrentTime(internal::Access::Raw(*this), time);
}
inline double Animation::playbackRate() const {
  return keno_Animation_playbackRate(internal::Access::Raw(*this));
}
inline bool Animation::setPlaybackRate(double rate) const {
  return keno_Animation_setPlaybackRate(internal::Access::Raw(*this), rate);
}
inline bool Animation::updatePlaybackRate(double rate) const {
  return keno_Animation_updatePlaybackRate(internal::Access::Raw(*this), rate);
}
inline bool Animation::play() const {
  return keno_Animation_play(internal::Access::Raw(*this));
}
inline bool Animation::pause() const {
  return keno_Animation_pause(internal::Access::Raw(*this));
}
inline bool Animation::reverse() const {
  return keno_Animation_reverse(internal::Access::Raw(*this));
}
inline bool Animation::finish() const {
  return keno_Animation_finish(internal::Access::Raw(*this));
}
inline void Animation::cancel() const {
  keno_Animation_cancel(internal::Access::Raw(*this));
}
inline bool Animation::commitStyles() const {
  return keno_Animation_commitStyles(internal::Access::Raw(*this));
}
inline void Animation::persist() const {
  keno_Animation_persist(internal::Access::Raw(*this));
}
inline std::string Animation::replaceState() const {
  std::string result;
  keno_Animation_replaceState(internal::Access::Raw(*this), internal::SinkTo(&result));
  return result;
}

// Range
inline Node Range::startContainer() const {
  return internal::Access::Adopt<Node>(keno_Range_startContainer(internal::Access::Raw(*this)));
}
inline unsigned Range::startOffset() const {
  return keno_Range_startOffset(internal::Access::Raw(*this));
}
inline Node Range::endContainer() const {
  return internal::Access::Adopt<Node>(keno_Range_endContainer(internal::Access::Raw(*this)));
}
inline unsigned Range::endOffset() const {
  return keno_Range_endOffset(internal::Access::Raw(*this));
}
inline bool Range::collapsed() const {
  return keno_Range_collapsed(internal::Access::Raw(*this));
}
inline Node Range::commonAncestorContainer() const {
  return internal::Access::Adopt<Node>(keno_Range_commonAncestorContainer(internal::Access::Raw(*this)));
}
inline bool Range::setStart(const Node& node, unsigned offset) const {
  return keno_Range_setStart(internal::Access::Raw(*this), internal::Access::Raw(node), offset);
}
inline bool Range::setEnd(const Node& node, unsigned offset) const {
  return keno_Range_setEnd(internal::Access::Raw(*this), internal::Access::Raw(node), offset);
}
inline bool Range::setStartBefore(const Node& node) const {
  return keno_Range_setStartBefore(internal::Access::Raw(*this), internal::Access::Raw(node));
}
inline bool Range::setStartAfter(const Node& node) const {
  return keno_Range_setStartAfter(internal::Access::Raw(*this), internal::Access::Raw(node));
}
inline bool Range::setEndBefore(const Node& node) const {
  return keno_Range_setEndBefore(internal::Access::Raw(*this), internal::Access::Raw(node));
}
inline bool Range::setEndAfter(const Node& node) const {
  return keno_Range_setEndAfter(internal::Access::Raw(*this), internal::Access::Raw(node));
}
inline void Range::collapse(bool toStart) const {
  keno_Range_collapse(internal::Access::Raw(*this), toStart);
}
inline bool Range::selectNode(const Node& node) const {
  return keno_Range_selectNode(internal::Access::Raw(*this), internal::Access::Raw(node));
}
inline bool Range::selectNodeContents(const Node& node) const {
  return keno_Range_selectNodeContents(internal::Access::Raw(*this), internal::Access::Raw(node));
}
inline std::optional<int> Range::compareBoundaryPoints(int how, const Range& other) const {
  int result = 0;
  return keno_Range_compareBoundaryPoints(internal::Access::Raw(*this), how, internal::Access::Raw(other), &result) ? std::optional<int>(result) : std::nullopt;
}
inline std::optional<int> Range::comparePoint(const Node& node, unsigned offset) const {
  int result = 0;
  return keno_Range_comparePoint(internal::Access::Raw(*this), internal::Access::Raw(node), offset, &result) ? std::optional<int>(result) : std::nullopt;
}
inline bool Range::isPointInRange(const Node& node, unsigned offset) const {
  return keno_Range_isPointInRange(internal::Access::Raw(*this), internal::Access::Raw(node), offset);
}
inline bool Range::intersectsNode(const Node& node) const {
  return keno_Range_intersectsNode(internal::Access::Raw(*this), internal::Access::Raw(node));
}
inline bool Range::deleteContents() const {
  return keno_Range_deleteContents(internal::Access::Raw(*this));
}
inline DocumentFragment Range::extractContents() const {
  return internal::Access::Adopt<DocumentFragment>(keno_Range_extractContents(internal::Access::Raw(*this)));
}
inline DocumentFragment Range::cloneContents() const {
  return internal::Access::Adopt<DocumentFragment>(keno_Range_cloneContents(internal::Access::Raw(*this)));
}
inline bool Range::insertNode(const Node& node) const {
  return keno_Range_insertNode(internal::Access::Raw(*this), internal::Access::Raw(node));
}
inline bool Range::surroundContents(const Node& newParent) const {
  return keno_Range_surroundContents(internal::Access::Raw(*this), internal::Access::Raw(newParent));
}
inline DocumentFragment Range::createContextualFragment(std::string_view html) const {
  return internal::Access::Adopt<DocumentFragment>(keno_Range_createContextualFragment(internal::Access::Raw(*this), internal::ToC(html)));
}
inline Range Range::cloneRange() const {
  return internal::Access::Adopt<Range>(keno_Range_cloneRange(internal::Access::Raw(*this)));
}
inline std::string Range::toString() const {
  std::string result;
  keno_Range_toString(internal::Access::Raw(*this), internal::SinkTo(&result));
  return result;
}
inline DOMRect Range::getBoundingClientRect() const {
  return internal::FromC(keno_Range_getBoundingClientRect(internal::Access::Raw(*this)));
}
inline std::vector<DOMRect> Range::getClientRects() const {
  std::vector<DOMRect> result;
  keno_Range_getClientRects(internal::Access::Raw(*this), internal::SinkTo(&result));
  return result;
}

// Selection
inline Node Selection::anchorNode() const {
  return internal::Access::Adopt<Node>(keno_Selection_anchorNode(internal::Access::Raw(*this)));
}
inline unsigned Selection::anchorOffset() const {
  return keno_Selection_anchorOffset(internal::Access::Raw(*this));
}
inline Node Selection::focusNode() const {
  return internal::Access::Adopt<Node>(keno_Selection_focusNode(internal::Access::Raw(*this)));
}
inline unsigned Selection::focusOffset() const {
  return keno_Selection_focusOffset(internal::Access::Raw(*this));
}
inline bool Selection::isCollapsed() const {
  return keno_Selection_isCollapsed(internal::Access::Raw(*this));
}
inline unsigned Selection::rangeCount() const {
  return keno_Selection_rangeCount(internal::Access::Raw(*this));
}
inline std::string Selection::type() const {
  std::string result;
  keno_Selection_type(internal::Access::Raw(*this), internal::SinkTo(&result));
  return result;
}
inline std::string Selection::direction() const {
  std::string result;
  keno_Selection_direction(internal::Access::Raw(*this), internal::SinkTo(&result));
  return result;
}
inline std::string Selection::toString() const {
  std::string result;
  keno_Selection_toString(internal::Access::Raw(*this), internal::SinkTo(&result));
  return result;
}
inline Range Selection::getRangeAt(unsigned index) const {
  return internal::Access::Adopt<Range>(keno_Selection_getRangeAt(internal::Access::Raw(*this), index));
}
inline void Selection::addRange(const Range& range) const {
  keno_Selection_addRange(internal::Access::Raw(*this), internal::Access::Raw(range));
}
inline bool Selection::removeRange(const Range& range) const {
  return keno_Selection_removeRange(internal::Access::Raw(*this), internal::Access::Raw(range));
}
inline void Selection::removeAllRanges() const {
  keno_Selection_removeAllRanges(internal::Access::Raw(*this));
}
inline bool Selection::collapse(const Node& node, unsigned offset) const {
  return keno_Selection_collapse(internal::Access::Raw(*this), internal::Access::Raw(node), offset);
}
inline bool Selection::collapseToStart() const {
  return keno_Selection_collapseToStart(internal::Access::Raw(*this));
}
inline bool Selection::collapseToEnd() const {
  return keno_Selection_collapseToEnd(internal::Access::Raw(*this));
}
inline bool Selection::extend(const Node& node, unsigned offset) const {
  return keno_Selection_extend(internal::Access::Raw(*this), internal::Access::Raw(node), offset);
}
inline bool Selection::setBaseAndExtent(const Node& anchor, unsigned anchorOffset, const Node& focus, unsigned focusOffset) const {
  return keno_Selection_setBaseAndExtent(internal::Access::Raw(*this), internal::Access::Raw(anchor), anchorOffset, internal::Access::Raw(focus), focusOffset);
}
inline bool Selection::selectAllChildren(const Node& node) const {
  return keno_Selection_selectAllChildren(internal::Access::Raw(*this), internal::Access::Raw(node));
}
inline bool Selection::containsNode(const Node& node, bool allowPartial) const {
  return keno_Selection_containsNode(internal::Access::Raw(*this), internal::Access::Raw(node), allowPartial);
}
inline void Selection::deleteFromDocument() const {
  keno_Selection_deleteFromDocument(internal::Access::Raw(*this));
}
inline void Selection::modify(std::string_view alter, std::string_view direction, std::string_view granularity) const {
  keno_Selection_modify(internal::Access::Raw(*this), internal::ToC(alter), internal::ToC(direction), internal::ToC(granularity));
}

// File
inline std::string File::name() const {
  std::string result;
  keno_File_name(internal::Access::Raw(*this), internal::SinkTo(&result));
  return result;
}
inline std::string File::path() const {
  std::string result;
  keno_File_path(internal::Access::Raw(*this), internal::SinkTo(&result));
  return result;
}
inline std::string File::type() const {
  std::string result;
  keno_File_type(internal::Access::Raw(*this), internal::SinkTo(&result));
  return result;
}
inline uint64_t File::size() const {
  return keno_File_size(internal::Access::Raw(*this));
}
inline double File::lastModified() const {
  return keno_File_lastModified(internal::Access::Raw(*this));
}

// DataTransfer
inline std::string DataTransfer::dropEffect() const {
  std::string result;
  keno_DataTransfer_dropEffect(internal::Access::Raw(*this), internal::SinkTo(&result));
  return result;
}
inline void DataTransfer::setDropEffect(std::string_view effect) const {
  keno_DataTransfer_setDropEffect(internal::Access::Raw(*this), internal::ToC(effect));
}
inline std::string DataTransfer::effectAllowed() const {
  std::string result;
  keno_DataTransfer_effectAllowed(internal::Access::Raw(*this), internal::SinkTo(&result));
  return result;
}
inline void DataTransfer::setEffectAllowed(std::string_view effect) const {
  keno_DataTransfer_setEffectAllowed(internal::Access::Raw(*this), internal::ToC(effect));
}
inline std::vector<std::string> DataTransfer::types() const {
  std::vector<std::string> result;
  keno_DataTransfer_types(internal::Access::Raw(*this), internal::SinkTo(&result));
  return result;
}
inline std::string DataTransfer::getData(std::string_view format) const {
  std::string result;
  keno_DataTransfer_getData(internal::Access::Raw(*this), internal::ToC(format), internal::SinkTo(&result));
  return result;
}
inline void DataTransfer::setData(std::string_view format, std::string_view data) const {
  keno_DataTransfer_setData(internal::Access::Raw(*this), internal::ToC(format), internal::ToC(data));
}
inline void DataTransfer::clearData() const {
  keno_DataTransfer_clearData(internal::Access::Raw(*this));
}
inline void DataTransfer::clearData(std::string_view format) const {
  keno_DataTransfer_clearData_format(internal::Access::Raw(*this), internal::ToC(format));
}
inline void DataTransfer::setDragImage(const Element& image, int x, int y) const {
  keno_DataTransfer_setDragImage(internal::Access::Raw(*this), internal::Access::Raw(image), x, y);
}
inline std::vector<File> DataTransfer::files() const {
  std::vector<File> result;
  keno_DataTransfer_files(internal::Access::Raw(*this), internal::SinkTo(&result));
  return result;
}

// FormControl
template <typename Self>
inline std::string FormControl<Self>::name() const {
  std::string result;
  keno_FormControl_name(internal::Access::Raw(static_cast<const Self&>(*this)), internal::SinkTo(&result));
  return result;
}
template <typename Self>
inline void FormControl<Self>::setName(std::string_view name) const {
  keno_FormControl_setName(internal::Access::Raw(static_cast<const Self&>(*this)), internal::ToC(name));
}
template <typename Self>
inline std::string FormControl<Self>::type() const {
  std::string result;
  keno_FormControl_type(internal::Access::Raw(static_cast<const Self&>(*this)), internal::SinkTo(&result));
  return result;
}
template <typename Self>
inline bool FormControl<Self>::disabled() const {
  return keno_FormControl_disabled(internal::Access::Raw(static_cast<const Self&>(*this)));
}
template <typename Self>
inline void FormControl<Self>::setDisabled(bool disabled) const {
  keno_FormControl_setDisabled(internal::Access::Raw(static_cast<const Self&>(*this)), disabled);
}
template <typename Self>
inline HTMLFormElement FormControl<Self>::form() const {
  return internal::Access::Adopt<HTMLFormElement>(keno_FormControl_form(internal::Access::Raw(static_cast<const Self&>(*this))));
}
template <typename Self>
inline bool FormControl<Self>::willValidate() const {
  return keno_FormControl_willValidate(internal::Access::Raw(static_cast<const Self&>(*this)));
}
template <typename Self>
inline bool FormControl<Self>::checkValidity() const {
  return keno_FormControl_checkValidity(internal::Access::Raw(static_cast<const Self&>(*this)));
}
template <typename Self>
inline bool FormControl<Self>::reportValidity() const {
  return keno_FormControl_reportValidity(internal::Access::Raw(static_cast<const Self&>(*this)));
}
template <typename Self>
inline std::string FormControl<Self>::validationMessage() const {
  std::string result;
  keno_FormControl_validationMessage(internal::Access::Raw(static_cast<const Self&>(*this)), internal::SinkTo(&result));
  return result;
}
template <typename Self>
inline void FormControl<Self>::setCustomValidity(std::string_view message) const {
  keno_FormControl_setCustomValidity(internal::Access::Raw(static_cast<const Self&>(*this)), internal::ToC(message));
}

// TextControl
template <typename Self>
inline std::string TextControl<Self>::value() const {
  std::string result;
  keno_TextControl_value(internal::Access::Raw(static_cast<const Self&>(*this)), internal::SinkTo(&result));
  return result;
}
template <typename Self>
inline bool TextControl<Self>::setValue(std::string_view value) const {
  return keno_TextControl_setValue(internal::Access::Raw(static_cast<const Self&>(*this)), internal::ToC(value));
}
template <typename Self>
inline std::string TextControl<Self>::defaultValue() const {
  std::string result;
  keno_TextControl_defaultValue(internal::Access::Raw(static_cast<const Self&>(*this)), internal::SinkTo(&result));
  return result;
}
template <typename Self>
inline void TextControl<Self>::setDefaultValue(std::string_view value) const {
  keno_TextControl_setDefaultValue(internal::Access::Raw(static_cast<const Self&>(*this)), internal::ToC(value));
}
template <typename Self>
inline std::string TextControl<Self>::placeholder() const {
  std::string result;
  keno_TextControl_placeholder(internal::Access::Raw(static_cast<const Self&>(*this)), internal::SinkTo(&result));
  return result;
}
template <typename Self>
inline void TextControl<Self>::setPlaceholder(std::string_view text) const {
  keno_TextControl_setPlaceholder(internal::Access::Raw(static_cast<const Self&>(*this)), internal::ToC(text));
}
template <typename Self>
inline bool TextControl<Self>::readOnly() const {
  return keno_TextControl_readOnly(internal::Access::Raw(static_cast<const Self&>(*this)));
}
template <typename Self>
inline void TextControl<Self>::setReadOnly(bool readOnly) const {
  keno_TextControl_setReadOnly(internal::Access::Raw(static_cast<const Self&>(*this)), readOnly);
}
template <typename Self>
inline bool TextControl<Self>::required() const {
  return keno_TextControl_required(internal::Access::Raw(static_cast<const Self&>(*this)));
}
template <typename Self>
inline void TextControl<Self>::setRequired(bool required) const {
  keno_TextControl_setRequired(internal::Access::Raw(static_cast<const Self&>(*this)), required);
}
template <typename Self>
inline void TextControl<Self>::select() const {
  keno_TextControl_select(internal::Access::Raw(static_cast<const Self&>(*this)));
}
template <typename Self>
inline std::optional<unsigned> TextControl<Self>::selectionStart() const {
  unsigned result = 0;
  return keno_TextControl_selectionStart(internal::Access::Raw(static_cast<const Self&>(*this)), &result) ? std::optional<unsigned>(result) : std::nullopt;
}
template <typename Self>
inline std::optional<unsigned> TextControl<Self>::selectionEnd() const {
  unsigned result = 0;
  return keno_TextControl_selectionEnd(internal::Access::Raw(static_cast<const Self&>(*this)), &result) ? std::optional<unsigned>(result) : std::nullopt;
}
template <typename Self>
inline bool TextControl<Self>::setSelectionRange(unsigned start, unsigned end, std::string_view direction) const {
  return keno_TextControl_setSelectionRange(internal::Access::Raw(static_cast<const Self&>(*this)), start, end, internal::ToC(direction));
}
template <typename Self>
inline bool TextControl<Self>::setRangeText(std::string_view replacement) const {
  return keno_TextControl_setRangeText(internal::Access::Raw(static_cast<const Self&>(*this)), internal::ToC(replacement));
}

// HTMLInputElement
inline void HTMLInputElement::setType(std::string_view type) const {
  keno_HTMLInputElement_setType(internal::Access::Raw(*this), internal::ToC(type));
}
inline bool HTMLInputElement::checked() const {
  return keno_HTMLInputElement_checked(internal::Access::Raw(*this));
}
inline void HTMLInputElement::setChecked(bool checked) const {
  keno_HTMLInputElement_setChecked(internal::Access::Raw(*this), checked);
}
inline bool HTMLInputElement::indeterminate() const {
  return keno_HTMLInputElement_indeterminate(internal::Access::Raw(*this));
}
inline void HTMLInputElement::setIndeterminate(bool indeterminate) const {
  keno_HTMLInputElement_setIndeterminate(internal::Access::Raw(*this), indeterminate);
}
inline double HTMLInputElement::valueAsNumber() const {
  return keno_HTMLInputElement_valueAsNumber(internal::Access::Raw(*this));
}
inline bool HTMLInputElement::setValueAsNumber(double value) const {
  return keno_HTMLInputElement_setValueAsNumber(internal::Access::Raw(*this), value);
}
inline std::string HTMLInputElement::min() const {
  std::string result;
  keno_HTMLInputElement_min(internal::Access::Raw(*this), internal::SinkTo(&result));
  return result;
}
inline void HTMLInputElement::setMin(std::string_view min) const {
  keno_HTMLInputElement_setMin(internal::Access::Raw(*this), internal::ToC(min));
}
inline std::string HTMLInputElement::max() const {
  std::string result;
  keno_HTMLInputElement_max(internal::Access::Raw(*this), internal::SinkTo(&result));
  return result;
}
inline void HTMLInputElement::setMax(std::string_view max) const {
  keno_HTMLInputElement_setMax(internal::Access::Raw(*this), internal::ToC(max));
}
inline std::string HTMLInputElement::step() const {
  std::string result;
  keno_HTMLInputElement_step(internal::Access::Raw(*this), internal::SinkTo(&result));
  return result;
}
inline void HTMLInputElement::setStep(std::string_view step) const {
  keno_HTMLInputElement_setStep(internal::Access::Raw(*this), internal::ToC(step));
}
inline bool HTMLInputElement::stepUp(int n) const {
  return keno_HTMLInputElement_stepUp(internal::Access::Raw(*this), n);
}
inline bool HTMLInputElement::stepDown(int n) const {
  return keno_HTMLInputElement_stepDown(internal::Access::Raw(*this), n);
}

// HTMLTextAreaElement
inline unsigned HTMLTextAreaElement::textLength() const {
  return keno_HTMLTextAreaElement_textLength(internal::Access::Raw(*this));
}

// HTMLButtonElement
inline void HTMLButtonElement::setType(std::string_view type) const {
  keno_HTMLButtonElement_setType(internal::Access::Raw(*this), internal::ToC(type));
}
inline std::string HTMLButtonElement::value() const {
  std::string result;
  keno_HTMLButtonElement_value(internal::Access::Raw(*this), internal::SinkTo(&result));
  return result;
}
inline void HTMLButtonElement::setValue(std::string_view value) const {
  keno_HTMLButtonElement_setValue(internal::Access::Raw(*this), internal::ToC(value));
}

// HTMLSelectElement
inline std::string HTMLSelectElement::value() const {
  std::string result;
  keno_HTMLSelectElement_value(internal::Access::Raw(*this), internal::SinkTo(&result));
  return result;
}
inline void HTMLSelectElement::setValue(std::string_view value) const {
  keno_HTMLSelectElement_setValue(internal::Access::Raw(*this), internal::ToC(value));
}
inline int HTMLSelectElement::selectedIndex() const {
  return keno_HTMLSelectElement_selectedIndex(internal::Access::Raw(*this));
}
inline void HTMLSelectElement::setSelectedIndex(int index) const {
  keno_HTMLSelectElement_setSelectedIndex(internal::Access::Raw(*this), index);
}
inline std::vector<HTMLOptionElement> HTMLSelectElement::options() const {
  std::vector<HTMLOptionElement> result;
  keno_HTMLSelectElement_options(internal::Access::Raw(*this), internal::SinkTo(&result));
  return result;
}
inline std::vector<HTMLOptionElement> HTMLSelectElement::selectedOptions() const {
  std::vector<HTMLOptionElement> result;
  keno_HTMLSelectElement_selectedOptions(internal::Access::Raw(*this), internal::SinkTo(&result));
  return result;
}
inline unsigned HTMLSelectElement::length() const {
  return keno_HTMLSelectElement_length(internal::Access::Raw(*this));
}
inline bool HTMLSelectElement::multiple() const {
  return keno_HTMLSelectElement_multiple(internal::Access::Raw(*this));
}
inline void HTMLSelectElement::setMultiple(bool multiple) const {
  keno_HTMLSelectElement_setMultiple(internal::Access::Raw(*this), multiple);
}
inline bool HTMLSelectElement::required() const {
  return keno_HTMLSelectElement_required(internal::Access::Raw(*this));
}
inline void HTMLSelectElement::setRequired(bool required) const {
  keno_HTMLSelectElement_setRequired(internal::Access::Raw(*this), required);
}

// HTMLOptionElement
inline std::string HTMLOptionElement::value() const {
  std::string result;
  keno_HTMLOptionElement_value(internal::Access::Raw(*this), internal::SinkTo(&result));
  return result;
}
inline void HTMLOptionElement::setValue(std::string_view value) const {
  keno_HTMLOptionElement_setValue(internal::Access::Raw(*this), internal::ToC(value));
}
inline std::string HTMLOptionElement::text() const {
  std::string result;
  keno_HTMLOptionElement_text(internal::Access::Raw(*this), internal::SinkTo(&result));
  return result;
}
inline void HTMLOptionElement::setText(std::string_view text) const {
  keno_HTMLOptionElement_setText(internal::Access::Raw(*this), internal::ToC(text));
}
inline std::string HTMLOptionElement::label() const {
  std::string result;
  keno_HTMLOptionElement_label(internal::Access::Raw(*this), internal::SinkTo(&result));
  return result;
}
inline int HTMLOptionElement::index() const {
  return keno_HTMLOptionElement_index(internal::Access::Raw(*this));
}
inline bool HTMLOptionElement::selected() const {
  return keno_HTMLOptionElement_selected(internal::Access::Raw(*this));
}
inline void HTMLOptionElement::setSelected(bool selected) const {
  keno_HTMLOptionElement_setSelected(internal::Access::Raw(*this), selected);
}
inline bool HTMLOptionElement::disabled() const {
  return keno_HTMLOptionElement_disabled(internal::Access::Raw(*this));
}
inline void HTMLOptionElement::setDisabled(bool disabled) const {
  keno_HTMLOptionElement_setDisabled(internal::Access::Raw(*this), disabled);
}

// HTMLFormElement
inline std::string HTMLFormElement::name() const {
  std::string result;
  keno_HTMLFormElement_name(internal::Access::Raw(*this), internal::SinkTo(&result));
  return result;
}
inline std::vector<Element> HTMLFormElement::elements() const {
  std::vector<Element> result;
  keno_HTMLFormElement_elements(internal::Access::Raw(*this), internal::SinkTo(&result));
  return result;
}
inline unsigned HTMLFormElement::length() const {
  return keno_HTMLFormElement_length(internal::Access::Raw(*this));
}
inline bool HTMLFormElement::requestSubmit() const {
  return keno_HTMLFormElement_requestSubmit(internal::Access::Raw(*this));
}
inline bool HTMLFormElement::requestSubmit(const Element& submitter) const {
  return keno_HTMLFormElement_requestSubmit_submitter(internal::Access::Raw(*this), internal::Access::Raw(submitter));
}
inline void HTMLFormElement::submit() const {
  keno_HTMLFormElement_submit(internal::Access::Raw(*this));
}
inline void HTMLFormElement::reset() const {
  keno_HTMLFormElement_reset(internal::Access::Raw(*this));
}
inline bool HTMLFormElement::checkValidity() const {
  return keno_HTMLFormElement_checkValidity(internal::Access::Raw(*this));
}
inline bool HTMLFormElement::reportValidity() const {
  return keno_HTMLFormElement_reportValidity(internal::Access::Raw(*this));
}

// MediaQueryList
inline bool MediaQueryList::matches() const {
  return keno_MediaQueryList_matches(internal::Access::Raw(*this));
}
inline std::string MediaQueryList::media() const {
  std::string result;
  keno_MediaQueryList_media(internal::Access::Raw(*this), internal::SinkTo(&result));
  return result;
}

// Clipboard
inline std::string Clipboard::readText() const {
  std::string result;
  keno_Clipboard_readText(internal::Access::Raw(window_), internal::SinkTo(&result));
  return result;
}
inline bool Clipboard::writeText(std::string_view text) const {
  return keno_Clipboard_writeText(internal::Access::Raw(window_), internal::ToC(text));
}

// Window
inline Document Window::document() const {
  return internal::Access::Adopt<Document>(keno_Window_document(internal::Access::Raw(*this)));
}
inline int Window::innerWidth() const {
  return keno_Window_innerWidth(internal::Access::Raw(*this));
}
inline int Window::innerHeight() const {
  return keno_Window_innerHeight(internal::Access::Raw(*this));
}
inline int Window::outerWidth() const {
  return keno_Window_outerWidth(internal::Access::Raw(*this));
}
inline int Window::outerHeight() const {
  return keno_Window_outerHeight(internal::Access::Raw(*this));
}
inline double Window::devicePixelRatio() const {
  return keno_Window_devicePixelRatio(internal::Access::Raw(*this));
}
inline double Window::scrollX() const {
  return keno_Window_scrollX(internal::Access::Raw(*this));
}
inline double Window::scrollY() const {
  return keno_Window_scrollY(internal::Access::Raw(*this));
}
inline bool Window::scrollTo(double x, double y) const {
  return keno_Window_scrollTo(internal::Access::Raw(*this), x, y);
}
inline bool Window::scrollTo(const ScrollToOptions& options) const {
  internal::CScrollToOptions c_options(options);
  return keno_Window_scrollTo_options(internal::Access::Raw(*this), &c_options.value);
}
inline bool Window::scrollBy(double x, double y) const {
  return keno_Window_scrollBy(internal::Access::Raw(*this), x, y);
}
inline bool Window::scrollBy(const ScrollToOptions& options) const {
  internal::CScrollToOptions c_options(options);
  return keno_Window_scrollBy_options(internal::Access::Raw(*this), &c_options.value);
}
inline CSSStyleDeclaration Window::getComputedStyle(const Element& element, std::string_view pseudoElement) const {
  return internal::Access::Adopt<CSSStyleDeclaration>(keno_Window_getComputedStyle(internal::Access::Raw(*this), internal::Access::Raw(element), internal::ToC(pseudoElement)));
}
inline MediaQueryList Window::matchMedia(std::string_view query) const {
  return internal::Access::Adopt<MediaQueryList>(keno_Window_matchMedia(internal::Access::Raw(*this), internal::ToC(query)));
}
inline Selection Window::getSelection() const {
  return internal::Access::Adopt<Selection>(keno_Window_getSelection(internal::Access::Raw(*this)));
}
inline void Window::clearTimeout(int id) const {
  keno_Window_clearTimeout(internal::Access::Raw(*this), id);
}
inline void Window::clearInterval(int id) const {
  keno_Window_clearInterval(internal::Access::Raw(*this), id);
}
inline void Window::cancelAnimationFrame(int id) const {
  keno_Window_cancelAnimationFrame(internal::Access::Raw(*this), id);
}

// Checked casts: whether the object is of that class
template <>
inline CustomEvent Event::as<CustomEvent>() const {
  return keno_Event_isCustomEvent(internal::Access::Raw(*this))
             ? internal::Access::Cast<CustomEvent>(*this)
             : CustomEvent();
}
template <>
inline MouseEvent Event::as<MouseEvent>() const {
  return keno_Event_isMouseEvent(internal::Access::Raw(*this))
             ? internal::Access::Cast<MouseEvent>(*this)
             : MouseEvent();
}
template <>
inline KeyboardEvent Event::as<KeyboardEvent>() const {
  return keno_Event_isKeyboardEvent(internal::Access::Raw(*this))
             ? internal::Access::Cast<KeyboardEvent>(*this)
             : KeyboardEvent();
}
template <>
inline InputEvent Event::as<InputEvent>() const {
  return keno_Event_isInputEvent(internal::Access::Raw(*this))
             ? internal::Access::Cast<InputEvent>(*this)
             : InputEvent();
}
template <>
inline PointerEvent Event::as<PointerEvent>() const {
  return keno_Event_isPointerEvent(internal::Access::Raw(*this))
             ? internal::Access::Cast<PointerEvent>(*this)
             : PointerEvent();
}
template <>
inline WheelEvent Event::as<WheelEvent>() const {
  return keno_Event_isWheelEvent(internal::Access::Raw(*this))
             ? internal::Access::Cast<WheelEvent>(*this)
             : WheelEvent();
}
template <>
inline FocusEvent Event::as<FocusEvent>() const {
  return keno_Event_isFocusEvent(internal::Access::Raw(*this))
             ? internal::Access::Cast<FocusEvent>(*this)
             : FocusEvent();
}
template <>
inline SubmitEvent Event::as<SubmitEvent>() const {
  return keno_Event_isSubmitEvent(internal::Access::Raw(*this))
             ? internal::Access::Cast<SubmitEvent>(*this)
             : SubmitEvent();
}
template <>
inline MediaQueryListEvent Event::as<MediaQueryListEvent>() const {
  return keno_Event_isMediaQueryListEvent(internal::Access::Raw(*this))
             ? internal::Access::Cast<MediaQueryListEvent>(*this)
             : MediaQueryListEvent();
}
template <>
inline DragEvent Event::as<DragEvent>() const {
  return keno_Event_isDragEvent(internal::Access::Raw(*this))
             ? internal::Access::Cast<DragEvent>(*this)
             : DragEvent();
}
template <>
inline ClipboardEvent Event::as<ClipboardEvent>() const {
  return keno_Event_isClipboardEvent(internal::Access::Raw(*this))
             ? internal::Access::Cast<ClipboardEvent>(*this)
             : ClipboardEvent();
}
template <>
inline ToggleEvent Event::as<ToggleEvent>() const {
  return keno_Event_isToggleEvent(internal::Access::Raw(*this))
             ? internal::Access::Cast<ToggleEvent>(*this)
             : ToggleEvent();
}
template <>
inline AnimationEvent Event::as<AnimationEvent>() const {
  return keno_Event_isAnimationEvent(internal::Access::Raw(*this))
             ? internal::Access::Cast<AnimationEvent>(*this)
             : AnimationEvent();
}
template <>
inline TransitionEvent Event::as<TransitionEvent>() const {
  return keno_Event_isTransitionEvent(internal::Access::Raw(*this))
             ? internal::Access::Cast<TransitionEvent>(*this)
             : TransitionEvent();
}
template <>
inline CSSStyleRule CSSRule::as<CSSStyleRule>() const {
  return keno_CSSRule_isCSSStyleRule(internal::Access::Raw(*this))
             ? internal::Access::Cast<CSSStyleRule>(*this)
             : CSSStyleRule();
}
template <>
inline Node EventTarget::as<Node>() const {
  return keno_EventTarget_isNode(internal::Access::Raw(*this))
             ? internal::Access::Cast<Node>(*this)
             : Node();
}
template <>
inline CharacterData EventTarget::as<CharacterData>() const {
  return keno_EventTarget_isCharacterData(internal::Access::Raw(*this))
             ? internal::Access::Cast<CharacterData>(*this)
             : CharacterData();
}
template <>
inline Text EventTarget::as<Text>() const {
  return keno_EventTarget_isText(internal::Access::Raw(*this))
             ? internal::Access::Cast<Text>(*this)
             : Text();
}
template <>
inline Element EventTarget::as<Element>() const {
  return keno_EventTarget_isElement(internal::Access::Raw(*this))
             ? internal::Access::Cast<Element>(*this)
             : Element();
}
template <>
inline DocumentFragment EventTarget::as<DocumentFragment>() const {
  return keno_EventTarget_isDocumentFragment(internal::Access::Raw(*this))
             ? internal::Access::Cast<DocumentFragment>(*this)
             : DocumentFragment();
}
template <>
inline Document EventTarget::as<Document>() const {
  return keno_EventTarget_isDocument(internal::Access::Raw(*this))
             ? internal::Access::Cast<Document>(*this)
             : Document();
}
template <>
inline HTMLInputElement EventTarget::as<HTMLInputElement>() const {
  return keno_EventTarget_isHTMLInputElement(internal::Access::Raw(*this))
             ? internal::Access::Cast<HTMLInputElement>(*this)
             : HTMLInputElement();
}
template <>
inline HTMLTextAreaElement EventTarget::as<HTMLTextAreaElement>() const {
  return keno_EventTarget_isHTMLTextAreaElement(internal::Access::Raw(*this))
             ? internal::Access::Cast<HTMLTextAreaElement>(*this)
             : HTMLTextAreaElement();
}
template <>
inline HTMLButtonElement EventTarget::as<HTMLButtonElement>() const {
  return keno_EventTarget_isHTMLButtonElement(internal::Access::Raw(*this))
             ? internal::Access::Cast<HTMLButtonElement>(*this)
             : HTMLButtonElement();
}
template <>
inline HTMLSelectElement EventTarget::as<HTMLSelectElement>() const {
  return keno_EventTarget_isHTMLSelectElement(internal::Access::Raw(*this))
             ? internal::Access::Cast<HTMLSelectElement>(*this)
             : HTMLSelectElement();
}
template <>
inline HTMLOptionElement EventTarget::as<HTMLOptionElement>() const {
  return keno_EventTarget_isHTMLOptionElement(internal::Access::Raw(*this))
             ? internal::Access::Cast<HTMLOptionElement>(*this)
             : HTMLOptionElement();
}
template <>
inline HTMLFormElement EventTarget::as<HTMLFormElement>() const {
  return keno_EventTarget_isHTMLFormElement(internal::Access::Raw(*this))
             ? internal::Access::Cast<HTMLFormElement>(*this)
             : HTMLFormElement();
}
template <>
inline Window EventTarget::as<Window>() const {
  return keno_EventTarget_isWindow(internal::Access::Raw(*this))
             ? internal::Access::Cast<Window>(*this)
             : Window();
}
template <>
inline MediaQueryList EventTarget::as<MediaQueryList>() const {
  return keno_EventTarget_isMediaQueryList(internal::Access::Raw(*this))
             ? internal::Access::Cast<MediaQueryList>(*this)
             : MediaQueryList();
}
template <>
inline ShadowRoot EventTarget::as<ShadowRoot>() const {
  return keno_EventTarget_isShadowRoot(internal::Access::Raw(*this))
             ? internal::Access::Cast<ShadowRoot>(*this)
             : ShadowRoot();
}
template <>
inline HTMLTemplateElement EventTarget::as<HTMLTemplateElement>() const {
  return keno_EventTarget_isHTMLTemplateElement(internal::Access::Raw(*this))
             ? internal::Access::Cast<HTMLTemplateElement>(*this)
             : HTMLTemplateElement();
}
template <>
inline HTMLSlotElement EventTarget::as<HTMLSlotElement>() const {
  return keno_EventTarget_isHTMLSlotElement(internal::Access::Raw(*this))
             ? internal::Access::Cast<HTMLSlotElement>(*this)
             : HTMLSlotElement();
}
template <>
inline HTMLDialogElement EventTarget::as<HTMLDialogElement>() const {
  return keno_EventTarget_isHTMLDialogElement(internal::Access::Raw(*this))
             ? internal::Access::Cast<HTMLDialogElement>(*this)
             : HTMLDialogElement();
}
template <>
inline Animation EventTarget::as<Animation>() const {
  return keno_EventTarget_isAnimation(internal::Access::Raw(*this))
             ? internal::Access::Cast<Animation>(*this)
             : Animation();
}

}  // namespace keno

#endif  // KENOCHROME_DLL_KENO_CLIENT_DOM_H_
