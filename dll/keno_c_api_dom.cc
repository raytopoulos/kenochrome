// Copyright 2026 George Raftopoulos
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

// Generated from api/KenoApi.h by tools/gen_c_api.py. Don't edit.

#include "kenochrome/dll/keno_c_api_convert.h"

namespace keno::internal {

EventInit In(const KenoEventInit& c) {
  EventInit o;
  o.bubbles = c.bubbles;
  o.cancelable = c.cancelable;
  o.composed = c.composed;
  return o;
}

AddEventListenerOptions In(const KenoAddEventListenerOptions& c) {
  AddEventListenerOptions o;
  o.capture = c.capture;
  o.once = c.once;
  o.passive = In(c.passive);
  return o;
}

FocusOptions In(const KenoFocusOptions& c) {
  FocusOptions o;
  o.preventScroll = c.preventScroll;
  o.focusVisible = In(c.focusVisible);
  return o;
}

ScrollToOptions In(const KenoScrollToOptions& c) {
  ScrollToOptions o;
  o.left = In(c.left);
  o.top = In(c.top);
  o.behavior = In(c.behavior);
  return o;
}

ScrollIntoViewOptions In(const KenoScrollIntoViewOptions& c) {
  ScrollIntoViewOptions o;
  o.behavior = In(c.behavior);
  o.block = In(c.block);
  o.inlinePosition = In(c.inlinePosition);
  return o;
}

CSSStyleSheetInit In(const KenoCSSStyleSheetInit& c) {
  CSSStyleSheetInit o;
  o.media = In(c.media);
  o.disabled = c.disabled;
  return o;
}

KeyframeAnimationOptions In(const KenoKeyframeAnimationOptions& c) {
  KeyframeAnimationOptions o;
  o.duration = c.duration;
  o.delay = c.delay;
  o.endDelay = c.endDelay;
  o.iterations = c.iterations;
  o.iterationStart = c.iterationStart;
  o.easing = In(c.easing);
  o.direction = In(c.direction);
  o.fill = In(c.fill);
  o.composite = In(c.composite);
  o.id = In(c.id);
  return o;
}

ShadowRootInit In(const KenoShadowRootInit& c) {
  ShadowRootInit o;
  o.mode = In(c.mode);
  o.delegatesFocus = c.delegatesFocus;
  o.slotAssignment = In(c.slotAssignment);
  o.clonable = c.clonable;
  o.serializable = c.serializable;
  return o;
}

MutationObserverInit In(const KenoMutationObserverInit& c) {
  MutationObserverInit o;
  o.childList = c.childList;
  o.subtree = c.subtree;
  o.attributes = In(c.attributes);
  o.characterData = In(c.characterData);
  o.attributeOldValue = c.attributeOldValue;
  o.characterDataOldValue = c.characterDataOldValue;
  o.attributeFilter = InList<std::string>(c.attributeFilter, c.attributeFilterCount);
  return o;
}

ResizeObserverOptions In(const KenoResizeObserverOptions& c) {
  ResizeObserverOptions o;
  o.box = In(c.box);
  return o;
}

IntersectionObserverInit In(const KenoIntersectionObserverInit& c) {
  IntersectionObserverInit o;
  o.root = In<Element>(c.root);
  o.rootMargin = In(c.rootMargin);
  o.threshold = InList<double>(c.threshold, c.thresholdCount);
  return o;
}

}  // namespace keno::internal

using namespace keno;  // NOLINT: the names in KenoApi.h
using internal::In;
using internal::InList;
using internal::Out;

extern "C" {

// Event
void keno_Event_type(const KenoEvent* self, KenoStrSink result) {
  Out(In<Event>(self).type(), result);
}
KenoTarget* keno_Event_target(const KenoEvent* self) {
  return Out(In<Event>(self).target());
}
KenoTarget* keno_Event_currentTarget(const KenoEvent* self) {
  return Out(In<Event>(self).currentTarget());
}
bool keno_Event_bubbles(const KenoEvent* self) {
  return In<Event>(self).bubbles();
}
bool keno_Event_cancelable(const KenoEvent* self) {
  return In<Event>(self).cancelable();
}
bool keno_Event_defaultPrevented(const KenoEvent* self) {
  return In<Event>(self).defaultPrevented();
}
int keno_Event_eventPhase(const KenoEvent* self) {
  return In<Event>(self).eventPhase();
}
bool keno_Event_isTrusted(const KenoEvent* self) {
  return In<Event>(self).isTrusted();
}
void keno_Event_preventDefault(const KenoEvent* self) {
  In<Event>(self).preventDefault();
}
void keno_Event_stopPropagation(const KenoEvent* self) {
  In<Event>(self).stopPropagation();
}
void keno_Event_stopImmediatePropagation(const KenoEvent* self) {
  In<Event>(self).stopImmediatePropagation();
}

// MouseEvent
double keno_MouseEvent_clientX(const KenoEvent* self) {
  return In<MouseEvent>(self).clientX();
}
double keno_MouseEvent_clientY(const KenoEvent* self) {
  return In<MouseEvent>(self).clientY();
}
double keno_MouseEvent_offsetX(const KenoEvent* self) {
  return In<MouseEvent>(self).offsetX();
}
double keno_MouseEvent_offsetY(const KenoEvent* self) {
  return In<MouseEvent>(self).offsetY();
}
double keno_MouseEvent_pageX(const KenoEvent* self) {
  return In<MouseEvent>(self).pageX();
}
double keno_MouseEvent_pageY(const KenoEvent* self) {
  return In<MouseEvent>(self).pageY();
}
double keno_MouseEvent_screenX(const KenoEvent* self) {
  return In<MouseEvent>(self).screenX();
}
double keno_MouseEvent_screenY(const KenoEvent* self) {
  return In<MouseEvent>(self).screenY();
}
int keno_MouseEvent_button(const KenoEvent* self) {
  return In<MouseEvent>(self).button();
}
unsigned keno_MouseEvent_buttons(const KenoEvent* self) {
  return In<MouseEvent>(self).buttons();
}
int keno_MouseEvent_detail(const KenoEvent* self) {
  return In<MouseEvent>(self).detail();
}
bool keno_MouseEvent_ctrlKey(const KenoEvent* self) {
  return In<MouseEvent>(self).ctrlKey();
}
bool keno_MouseEvent_shiftKey(const KenoEvent* self) {
  return In<MouseEvent>(self).shiftKey();
}
bool keno_MouseEvent_altKey(const KenoEvent* self) {
  return In<MouseEvent>(self).altKey();
}
bool keno_MouseEvent_metaKey(const KenoEvent* self) {
  return In<MouseEvent>(self).metaKey();
}
KenoTarget* keno_MouseEvent_relatedTarget(const KenoEvent* self) {
  return Out(In<MouseEvent>(self).relatedTarget());
}

// PointerEvent
int keno_PointerEvent_pointerId(const KenoEvent* self) {
  return In<PointerEvent>(self).pointerId();
}
void keno_PointerEvent_pointerType(
    const KenoEvent* self,
    KenoStrSink result) {
  Out(In<PointerEvent>(self).pointerType(), result);
}
bool keno_PointerEvent_isPrimary(const KenoEvent* self) {
  return In<PointerEvent>(self).isPrimary();
}
double keno_PointerEvent_pressure(const KenoEvent* self) {
  return In<PointerEvent>(self).pressure();
}
double keno_PointerEvent_width(const KenoEvent* self) {
  return In<PointerEvent>(self).width();
}
double keno_PointerEvent_height(const KenoEvent* self) {
  return In<PointerEvent>(self).height();
}
int keno_PointerEvent_tiltX(const KenoEvent* self) {
  return In<PointerEvent>(self).tiltX();
}
int keno_PointerEvent_tiltY(const KenoEvent* self) {
  return In<PointerEvent>(self).tiltY();
}
int keno_PointerEvent_twist(const KenoEvent* self) {
  return In<PointerEvent>(self).twist();
}

// WheelEvent
double keno_WheelEvent_deltaX(const KenoEvent* self) {
  return In<WheelEvent>(self).deltaX();
}
double keno_WheelEvent_deltaY(const KenoEvent* self) {
  return In<WheelEvent>(self).deltaY();
}
double keno_WheelEvent_deltaZ(const KenoEvent* self) {
  return In<WheelEvent>(self).deltaZ();
}
unsigned keno_WheelEvent_deltaMode(const KenoEvent* self) {
  return In<WheelEvent>(self).deltaMode();
}

// FocusEvent
KenoTarget* keno_FocusEvent_relatedTarget(const KenoEvent* self) {
  return Out(In<FocusEvent>(self).relatedTarget());
}

// SubmitEvent
KenoTarget* keno_SubmitEvent_submitter(const KenoEvent* self) {
  return Out(In<SubmitEvent>(self).submitter());
}

// MediaQueryListEvent
bool keno_MediaQueryListEvent_matches(const KenoEvent* self) {
  return In<MediaQueryListEvent>(self).matches();
}
void keno_MediaQueryListEvent_media(
    const KenoEvent* self,
    KenoStrSink result) {
  Out(In<MediaQueryListEvent>(self).media(), result);
}

// KeyboardEvent
void keno_KeyboardEvent_key(const KenoEvent* self, KenoStrSink result) {
  Out(In<KeyboardEvent>(self).key(), result);
}
void keno_KeyboardEvent_code(const KenoEvent* self, KenoStrSink result) {
  Out(In<KeyboardEvent>(self).code(), result);
}
bool keno_KeyboardEvent_repeat(const KenoEvent* self) {
  return In<KeyboardEvent>(self).repeat();
}
bool keno_KeyboardEvent_isComposing(const KenoEvent* self) {
  return In<KeyboardEvent>(self).isComposing();
}
bool keno_KeyboardEvent_ctrlKey(const KenoEvent* self) {
  return In<KeyboardEvent>(self).ctrlKey();
}
bool keno_KeyboardEvent_shiftKey(const KenoEvent* self) {
  return In<KeyboardEvent>(self).shiftKey();
}
bool keno_KeyboardEvent_altKey(const KenoEvent* self) {
  return In<KeyboardEvent>(self).altKey();
}
bool keno_KeyboardEvent_metaKey(const KenoEvent* self) {
  return In<KeyboardEvent>(self).metaKey();
}

// InputEvent
void keno_InputEvent_data(const KenoEvent* self, KenoStrSink result) {
  Out(In<InputEvent>(self).data(), result);
}
void keno_InputEvent_inputType(const KenoEvent* self, KenoStrSink result) {
  Out(In<InputEvent>(self).inputType(), result);
}
bool keno_InputEvent_isComposing(const KenoEvent* self) {
  return In<InputEvent>(self).isComposing();
}

// DragEvent
KenoObject* keno_DragEvent_dataTransfer(const KenoEvent* self) {
  return Out(In<DragEvent>(self).dataTransfer());
}

// ClipboardEvent
KenoObject* keno_ClipboardEvent_clipboardData(const KenoEvent* self) {
  return Out(In<ClipboardEvent>(self).clipboardData());
}

// ToggleEvent
void keno_ToggleEvent_oldState(const KenoEvent* self, KenoStrSink result) {
  Out(In<ToggleEvent>(self).oldState(), result);
}
void keno_ToggleEvent_newState(const KenoEvent* self, KenoStrSink result) {
  Out(In<ToggleEvent>(self).newState(), result);
}

// AnimationEvent
void keno_AnimationEvent_animationName(
    const KenoEvent* self,
    KenoStrSink result) {
  Out(In<AnimationEvent>(self).animationName(), result);
}
double keno_AnimationEvent_elapsedTime(const KenoEvent* self) {
  return In<AnimationEvent>(self).elapsedTime();
}
void keno_AnimationEvent_pseudoElement(
    const KenoEvent* self,
    KenoStrSink result) {
  Out(In<AnimationEvent>(self).pseudoElement(), result);
}

// TransitionEvent
void keno_TransitionEvent_propertyName(
    const KenoEvent* self,
    KenoStrSink result) {
  Out(In<TransitionEvent>(self).propertyName(), result);
}
double keno_TransitionEvent_elapsedTime(const KenoEvent* self) {
  return In<TransitionEvent>(self).elapsedTime();
}
void keno_TransitionEvent_pseudoElement(
    const KenoEvent* self,
    KenoStrSink result) {
  Out(In<TransitionEvent>(self).pseudoElement(), result);
}

// EventTarget
bool keno_EventTarget_dispatchEvent(
    const KenoTarget* self,
    const KenoEvent* event) {
  return In<EventTarget>(self).dispatchEvent(In<Event>(event));
}

// Node
unsigned short keno_Node_nodeType(const KenoTarget* self) {
  return In<Node>(self).nodeType();
}
void keno_Node_nodeName(const KenoTarget* self, KenoStrSink result) {
  Out(In<Node>(self).nodeName(), result);
}
void keno_Node_textContent(const KenoTarget* self, KenoStrSink result) {
  Out(In<Node>(self).textContent(), result);
}
void keno_Node_setTextContent(const KenoTarget* self, KenoStr text) {
  In<Node>(self).setTextContent(In(text));
}
KenoTarget* keno_Node_parentNode(const KenoTarget* self) {
  return Out(In<Node>(self).parentNode());
}
KenoTarget* keno_Node_parentElement(const KenoTarget* self) {
  return Out(In<Node>(self).parentElement());
}
KenoTarget* keno_Node_ownerDocument(const KenoTarget* self) {
  return Out(In<Node>(self).ownerDocument());
}
void keno_Node_childNodes(const KenoTarget* self, KenoTargetSink result) {
  Out(In<Node>(self).childNodes(), result);
}
KenoTarget* keno_Node_firstChild(const KenoTarget* self) {
  return Out(In<Node>(self).firstChild());
}
KenoTarget* keno_Node_lastChild(const KenoTarget* self) {
  return Out(In<Node>(self).lastChild());
}
KenoTarget* keno_Node_previousSibling(const KenoTarget* self) {
  return Out(In<Node>(self).previousSibling());
}
KenoTarget* keno_Node_nextSibling(const KenoTarget* self) {
  return Out(In<Node>(self).nextSibling());
}
bool keno_Node_hasChildNodes(const KenoTarget* self) {
  return In<Node>(self).hasChildNodes();
}
bool keno_Node_isConnected(const KenoTarget* self) {
  return In<Node>(self).isConnected();
}
bool keno_Node_contains(const KenoTarget* self, const KenoTarget* other) {
  return In<Node>(self).contains(In<Node>(other));
}
KenoTarget* keno_Node_appendChild(
    const KenoTarget* self,
    const KenoTarget* child) {
  return Out(In<Node>(self).appendChild(In<Node>(child)));
}
KenoTarget* keno_Node_insertBefore(
    const KenoTarget* self,
    const KenoTarget* node,
    const KenoTarget* child) {
  return Out(In<Node>(self).insertBefore(In<Node>(node), In<Node>(child)));
}
KenoTarget* keno_Node_removeChild(
    const KenoTarget* self,
    const KenoTarget* child) {
  return Out(In<Node>(self).removeChild(In<Node>(child)));
}
KenoTarget* keno_Node_replaceChild(
    const KenoTarget* self,
    const KenoTarget* node,
    const KenoTarget* child) {
  return Out(In<Node>(self).replaceChild(In<Node>(node), In<Node>(child)));
}
KenoTarget* keno_Node_cloneNode(const KenoTarget* self, bool deep) {
  return Out(In<Node>(self).cloneNode(deep));
}

// ParentNode
void keno_ParentNode_children(const KenoTarget* self, KenoTargetSink result) {
  Out(In<Element>(self).children(), result);
}
KenoTarget* keno_ParentNode_firstElementChild(const KenoTarget* self) {
  return Out(In<Element>(self).firstElementChild());
}
KenoTarget* keno_ParentNode_lastElementChild(const KenoTarget* self) {
  return Out(In<Element>(self).lastElementChild());
}
unsigned keno_ParentNode_childElementCount(const KenoTarget* self) {
  return In<Element>(self).childElementCount();
}
KenoTarget* keno_ParentNode_querySelector(
    const KenoTarget* self,
    KenoStr selectors) {
  return Out(In<Element>(self).querySelector(In(selectors)));
}
void keno_ParentNode_querySelectorAll(
    const KenoTarget* self,
    KenoStr selectors,
    KenoTargetSink result) {
  Out(In<Element>(self).querySelectorAll(In(selectors)), result);
}
bool keno_ParentNode_appendItems(
    const KenoTarget* self,
    const KenoNodeOrString* items,
    size_t itemsCount) {
  return In<Element>(self).appendItems(InList<NodeOrString>(items, itemsCount));
}
bool keno_ParentNode_prependItems(
    const KenoTarget* self,
    const KenoNodeOrString* items,
    size_t itemsCount) {
  return In<Element>(self).prependItems(InList<NodeOrString>(items, itemsCount));
}
bool keno_ParentNode_replaceChildrenItems(
    const KenoTarget* self,
    const KenoNodeOrString* items,
    size_t itemsCount) {
  return In<Element>(self).replaceChildrenItems(InList<NodeOrString>(items, itemsCount));
}

// ChildNode
void keno_ChildNode_remove(const KenoTarget* self) {
  In<Element>(self).remove();
}
bool keno_ChildNode_beforeItems(
    const KenoTarget* self,
    const KenoNodeOrString* items,
    size_t itemsCount) {
  return In<Element>(self).beforeItems(InList<NodeOrString>(items, itemsCount));
}
bool keno_ChildNode_afterItems(
    const KenoTarget* self,
    const KenoNodeOrString* items,
    size_t itemsCount) {
  return In<Element>(self).afterItems(InList<NodeOrString>(items, itemsCount));
}
bool keno_ChildNode_replaceWithItems(
    const KenoTarget* self,
    const KenoNodeOrString* items,
    size_t itemsCount) {
  return In<Element>(self).replaceWithItems(InList<NodeOrString>(items, itemsCount));
}

// NonDocumentTypeChildNode
KenoTarget* keno_NonDocumentTypeChildNode_previousElementSibling(
    const KenoTarget* self) {
  return Out(In<Element>(self).previousElementSibling());
}
KenoTarget* keno_NonDocumentTypeChildNode_nextElementSibling(
    const KenoTarget* self) {
  return Out(In<Element>(self).nextElementSibling());
}

// NonElementParentNode
KenoTarget* keno_NonElementParentNode_getElementById(
    const KenoTarget* self,
    KenoStr id) {
  return Out(In<Document>(self).getElementById(In(id)));
}

// CharacterData
void keno_CharacterData_data(const KenoTarget* self, KenoStrSink result) {
  Out(In<CharacterData>(self).data(), result);
}
void keno_CharacterData_setData(const KenoTarget* self, KenoStr data) {
  In<CharacterData>(self).setData(In(data));
}
unsigned keno_CharacterData_length(const KenoTarget* self) {
  return In<CharacterData>(self).length();
}

// CSSStyleDeclaration
void keno_CSSStyleDeclaration_getPropertyValue(
    const KenoStyle* self,
    KenoStr property,
    KenoStrSink result) {
  Out(In<CSSStyleDeclaration>(self).getPropertyValue(In(property)), result);
}
bool keno_CSSStyleDeclaration_setProperty(
    const KenoStyle* self,
    KenoStr property,
    KenoStr value,
    KenoStr priority) {
  return In<CSSStyleDeclaration>(self).setProperty(In(property), In(value), In(priority));
}
void keno_CSSStyleDeclaration_removeProperty(
    const KenoStyle* self,
    KenoStr property,
    KenoStrSink result) {
  Out(In<CSSStyleDeclaration>(self).removeProperty(In(property)), result);
}
void keno_CSSStyleDeclaration_getPropertyPriority(
    const KenoStyle* self,
    KenoStr property,
    KenoStrSink result) {
  Out(In<CSSStyleDeclaration>(self).getPropertyPriority(In(property)), result);
}
unsigned keno_CSSStyleDeclaration_length(const KenoStyle* self) {
  return In<CSSStyleDeclaration>(self).length();
}
void keno_CSSStyleDeclaration_item(
    const KenoStyle* self,
    unsigned index,
    KenoStrSink result) {
  Out(In<CSSStyleDeclaration>(self).item(index), result);
}
void keno_CSSStyleDeclaration_cssText(
    const KenoStyle* self,
    KenoStrSink result) {
  Out(In<CSSStyleDeclaration>(self).cssText(), result);
}
bool keno_CSSStyleDeclaration_setCssText(
    const KenoStyle* self,
    KenoStr cssText) {
  return In<CSSStyleDeclaration>(self).setCssText(In(cssText));
}

// DOMTokenList
unsigned keno_DOMTokenList_length(const KenoTarget* self) {
  return In<Element>(self).classList().length();
}
void keno_DOMTokenList_item(
    const KenoTarget* self,
    unsigned index,
    KenoStrSink result) {
  Out(In<Element>(self).classList().item(index), result);
}
bool keno_DOMTokenList_contains(const KenoTarget* self, KenoStr token) {
  return In<Element>(self).classList().contains(In(token));
}
bool keno_DOMTokenList_toggle(
    const KenoTarget* self,
    KenoStr token,
    const bool* force) {
  return In<Element>(self).classList().toggle(In(token), In(force));
}
bool keno_DOMTokenList_replace(
    const KenoTarget* self,
    KenoStr token,
    KenoStr newToken) {
  return In<Element>(self).classList().replace(In(token), In(newToken));
}
void keno_DOMTokenList_value(const KenoTarget* self, KenoStrSink result) {
  Out(In<Element>(self).classList().value(), result);
}
void keno_DOMTokenList_setValue(const KenoTarget* self, KenoStr value) {
  In<Element>(self).classList().setValue(In(value));
}
bool keno_DOMTokenList_addTokens(
    const KenoTarget* self,
    const KenoStr* tokens,
    size_t tokensCount) {
  return In<Element>(self).classList().addTokens(InList<std::string_view>(tokens, tokensCount));
}
bool keno_DOMTokenList_removeTokens(
    const KenoTarget* self,
    const KenoStr* tokens,
    size_t tokensCount) {
  return In<Element>(self).classList().removeTokens(InList<std::string_view>(tokens, tokensCount));
}

// DOMStringMap
bool keno_DOMStringMap_has(const KenoTarget* self, KenoStr name) {
  return In<Element>(self).dataset().has(In(name));
}
void keno_DOMStringMap_get(
    const KenoTarget* self,
    KenoStr name,
    KenoStrSink result) {
  Out(In<Element>(self).dataset().get(In(name)), result);
}
bool keno_DOMStringMap_set(
    const KenoTarget* self,
    KenoStr name,
    KenoStr value) {
  return In<Element>(self).dataset().set(In(name), In(value));
}
void keno_DOMStringMap_remove(const KenoTarget* self, KenoStr name) {
  In<Element>(self).dataset().remove(In(name));
}
void keno_DOMStringMap_keys(const KenoTarget* self, KenoStrSink result) {
  Out(In<Element>(self).dataset().keys(), result);
}

// CSSRule
int keno_CSSRule_type(const KenoObject* self) {
  return In<CSSRule>(self).type();
}
void keno_CSSRule_cssText(const KenoObject* self, KenoStrSink result) {
  Out(In<CSSRule>(self).cssText(), result);
}
KenoObject* keno_CSSRule_parentRule(const KenoObject* self) {
  return Out(In<CSSRule>(self).parentRule());
}
KenoObject* keno_CSSRule_parentStyleSheet(const KenoObject* self) {
  return Out(In<CSSRule>(self).parentStyleSheet());
}
void keno_CSSRule_cssRules(const KenoObject* self, KenoObjectSink result) {
  Out(In<CSSRule>(self).cssRules(), result);
}

// CSSStyleRule
void keno_CSSStyleRule_selectorText(
    const KenoObject* self,
    KenoStrSink result) {
  Out(In<CSSStyleRule>(self).selectorText(), result);
}
void keno_CSSStyleRule_setSelectorText(
    const KenoObject* self,
    KenoStr selector) {
  In<CSSStyleRule>(self).setSelectorText(In(selector));
}
KenoStyle* keno_CSSStyleRule_style(const KenoObject* self) {
  return Out(In<CSSStyleRule>(self).style());
}

// CSSStyleSheet
void keno_CSSStyleSheet_cssRules(
    const KenoObject* self,
    KenoObjectSink result) {
  Out(In<CSSStyleSheet>(self).cssRules(), result);
}
bool keno_CSSStyleSheet_insertRule(
    const KenoObject* self,
    KenoStr rule,
    unsigned index) {
  return In<CSSStyleSheet>(self).insertRule(In(rule), index);
}
bool keno_CSSStyleSheet_deleteRule(const KenoObject* self, unsigned index) {
  return In<CSSStyleSheet>(self).deleteRule(index);
}
bool keno_CSSStyleSheet_replaceSync(const KenoObject* self, KenoStr cssText) {
  return In<CSSStyleSheet>(self).replaceSync(In(cssText));
}
bool keno_CSSStyleSheet_disabled(const KenoObject* self) {
  return In<CSSStyleSheet>(self).disabled();
}
void keno_CSSStyleSheet_setDisabled(const KenoObject* self, bool disabled) {
  In<CSSStyleSheet>(self).setDisabled(disabled);
}
KenoTarget* keno_CSSStyleSheet_ownerNode(const KenoObject* self) {
  return Out(In<CSSStyleSheet>(self).ownerNode());
}

// Element
void keno_Element_tagName(const KenoTarget* self, KenoStrSink result) {
  Out(In<Element>(self).tagName(), result);
}
void keno_Element_id(const KenoTarget* self, KenoStrSink result) {
  Out(In<Element>(self).id(), result);
}
void keno_Element_setId(const KenoTarget* self, KenoStr id) {
  In<Element>(self).setId(In(id));
}
void keno_Element_className(const KenoTarget* self, KenoStrSink result) {
  Out(In<Element>(self).className(), result);
}
void keno_Element_setClassName(const KenoTarget* self, KenoStr className) {
  In<Element>(self).setClassName(In(className));
}
KenoStyle* keno_Element_style(const KenoTarget* self) {
  return Out(In<Element>(self).style());
}
void keno_Element_getAttribute(
    const KenoTarget* self,
    KenoStr name,
    KenoStrSink result) {
  Out(In<Element>(self).getAttribute(In(name)), result);
}
bool keno_Element_hasAttribute(const KenoTarget* self, KenoStr name) {
  return In<Element>(self).hasAttribute(In(name));
}
void keno_Element_getAttributeNames(
    const KenoTarget* self,
    KenoStrSink result) {
  Out(In<Element>(self).getAttributeNames(), result);
}
bool keno_Element_setAttribute(
    const KenoTarget* self,
    KenoStr name,
    KenoStr value) {
  return In<Element>(self).setAttribute(In(name), In(value));
}
void keno_Element_removeAttribute(const KenoTarget* self, KenoStr name) {
  In<Element>(self).removeAttribute(In(name));
}
bool keno_Element_toggleAttribute(
    const KenoTarget* self,
    KenoStr name,
    const bool* force) {
  return In<Element>(self).toggleAttribute(In(name), In(force));
}
bool keno_Element_matches(const KenoTarget* self, KenoStr selectors) {
  return In<Element>(self).matches(In(selectors));
}
KenoTarget* keno_Element_closest(const KenoTarget* self, KenoStr selectors) {
  return Out(In<Element>(self).closest(In(selectors)));
}
void keno_Element_innerHTML(const KenoTarget* self, KenoStrSink result) {
  Out(In<Element>(self).innerHTML(), result);
}
bool keno_Element_setInnerHTML(const KenoTarget* self, KenoStr html) {
  return In<Element>(self).setInnerHTML(In(html));
}
void keno_Element_outerHTML(const KenoTarget* self, KenoStrSink result) {
  Out(In<Element>(self).outerHTML(), result);
}
void keno_Element_focus(
    const KenoTarget* self,
    const KenoFocusOptions* options) {
  In<Element>(self).focus(In(*options));
}
void keno_Element_blur(const KenoTarget* self) {
  In<Element>(self).blur();
}
void keno_Element_click(const KenoTarget* self) {
  In<Element>(self).click();
}
int keno_Element_tabIndex(const KenoTarget* self) {
  return In<Element>(self).tabIndex();
}
void keno_Element_setTabIndex(const KenoTarget* self, int index) {
  In<Element>(self).setTabIndex(index);
}
bool keno_Element_hidden(const KenoTarget* self) {
  return In<Element>(self).hidden();
}
void keno_Element_setHidden(const KenoTarget* self, bool hidden) {
  In<Element>(self).setHidden(hidden);
}
void keno_Element_innerText(const KenoTarget* self, KenoStrSink result) {
  Out(In<Element>(self).innerText(), result);
}
void keno_Element_setInnerText(const KenoTarget* self, KenoStr text) {
  In<Element>(self).setInnerText(In(text));
}
bool keno_Element_setPointerCapture(const KenoTarget* self, int pointerId) {
  return In<Element>(self).setPointerCapture(pointerId);
}
bool keno_Element_releasePointerCapture(
    const KenoTarget* self,
    int pointerId) {
  return In<Element>(self).releasePointerCapture(pointerId);
}
bool keno_Element_hasPointerCapture(const KenoTarget* self, int pointerId) {
  return In<Element>(self).hasPointerCapture(pointerId);
}
KenoRect keno_Element_getBoundingClientRect(const KenoTarget* self) {
  return Out(In<Element>(self).getBoundingClientRect());
}
void keno_Element_getClientRects(
    const KenoTarget* self,
    KenoRectSink result) {
  Out(In<Element>(self).getClientRects(), result);
}
int keno_Element_clientLeft(const KenoTarget* self) {
  return In<Element>(self).clientLeft();
}
int keno_Element_clientTop(const KenoTarget* self) {
  return In<Element>(self).clientTop();
}
int keno_Element_clientWidth(const KenoTarget* self) {
  return In<Element>(self).clientWidth();
}
int keno_Element_clientHeight(const KenoTarget* self) {
  return In<Element>(self).clientHeight();
}
int keno_Element_offsetLeft(const KenoTarget* self) {
  return In<Element>(self).offsetLeft();
}
int keno_Element_offsetTop(const KenoTarget* self) {
  return In<Element>(self).offsetTop();
}
int keno_Element_offsetWidth(const KenoTarget* self) {
  return In<Element>(self).offsetWidth();
}
int keno_Element_offsetHeight(const KenoTarget* self) {
  return In<Element>(self).offsetHeight();
}
KenoTarget* keno_Element_offsetParent(const KenoTarget* self) {
  return Out(In<Element>(self).offsetParent());
}
int keno_Element_scrollWidth(const KenoTarget* self) {
  return In<Element>(self).scrollWidth();
}
int keno_Element_scrollHeight(const KenoTarget* self) {
  return In<Element>(self).scrollHeight();
}
double keno_Element_scrollLeft(const KenoTarget* self) {
  return In<Element>(self).scrollLeft();
}
double keno_Element_scrollTop(const KenoTarget* self) {
  return In<Element>(self).scrollTop();
}
void keno_Element_setScrollLeft(const KenoTarget* self, double left) {
  In<Element>(self).setScrollLeft(left);
}
void keno_Element_setScrollTop(const KenoTarget* self, double top) {
  In<Element>(self).setScrollTop(top);
}
bool keno_Element_scrollTo(const KenoTarget* self, double x, double y) {
  return In<Element>(self).scrollTo(x, y);
}
bool keno_Element_scrollTo_options(
    const KenoTarget* self,
    const KenoScrollToOptions* options) {
  return In<Element>(self).scrollTo(In(*options));
}
bool keno_Element_scrollBy(const KenoTarget* self, double x, double y) {
  return In<Element>(self).scrollBy(x, y);
}
bool keno_Element_scrollBy_options(
    const KenoTarget* self,
    const KenoScrollToOptions* options) {
  return In<Element>(self).scrollBy(In(*options));
}
bool keno_Element_scrollIntoView(const KenoTarget* self, bool alignToTop) {
  return In<Element>(self).scrollIntoView(alignToTop);
}
bool keno_Element_scrollIntoView_options(
    const KenoTarget* self,
    const KenoScrollIntoViewOptions* options) {
  return In<Element>(self).scrollIntoView(In(*options));
}
KenoTarget* keno_Element_attachShadow(
    const KenoTarget* self,
    const KenoShadowRootInit* options) {
  return Out(In<Element>(self).attachShadow(In(*options)));
}
KenoTarget* keno_Element_shadowRoot(const KenoTarget* self) {
  return Out(In<Element>(self).shadowRoot());
}
void keno_Element_slot(const KenoTarget* self, KenoStrSink result) {
  Out(In<Element>(self).slot(), result);
}
void keno_Element_setSlot(const KenoTarget* self, KenoStr name) {
  In<Element>(self).setSlot(In(name));
}
KenoTarget* keno_Element_assignedSlot(const KenoTarget* self) {
  return Out(In<Element>(self).assignedSlot());
}
void keno_Element_getAnimations(
    const KenoTarget* self,
    bool subtree,
    KenoTargetSink result) {
  Out(In<Element>(self).getAnimations(subtree), result);
}
void keno_Element_popover(const KenoTarget* self, KenoStrSink result) {
  Out(In<Element>(self).popover(), result);
}
void keno_Element_setPopover(const KenoTarget* self, KenoStr popover) {
  In<Element>(self).setPopover(In(popover));
}
bool keno_Element_showPopover(const KenoTarget* self) {
  return In<Element>(self).showPopover();
}
bool keno_Element_showPopover_source(
    const KenoTarget* self,
    const KenoTarget* source) {
  return In<Element>(self).showPopover(In<Element>(source));
}
bool keno_Element_hidePopover(const KenoTarget* self) {
  return In<Element>(self).hidePopover();
}
bool keno_Element_togglePopover(const KenoTarget* self, const bool* force) {
  return In<Element>(self).togglePopover(In(force));
}

// DocumentOrShadowRoot
KenoTarget* keno_DocumentOrShadowRoot_activeElement(const KenoTarget* self) {
  return Out(In<Document>(self).activeElement());
}
KenoTarget* keno_DocumentOrShadowRoot_elementFromPoint(
    const KenoTarget* self,
    double x,
    double y) {
  return Out(In<Document>(self).elementFromPoint(x, y));
}
void keno_DocumentOrShadowRoot_elementsFromPoint(
    const KenoTarget* self,
    double x,
    double y,
    KenoTargetSink result) {
  Out(In<Document>(self).elementsFromPoint(x, y), result);
}
void keno_DocumentOrShadowRoot_styleSheets(
    const KenoTarget* self,
    KenoObjectSink result) {
  Out(In<Document>(self).styleSheets(), result);
}
void keno_DocumentOrShadowRoot_adoptedStyleSheets(
    const KenoTarget* self,
    KenoObjectSink result) {
  Out(In<Document>(self).adoptedStyleSheets(), result);
}
bool keno_DocumentOrShadowRoot_setAdoptedStyleSheets(
    const KenoTarget* self,
    const KenoObject* const* sheets,
    size_t sheetsCount) {
  return In<Document>(self).setAdoptedStyleSheets(InList<CSSStyleSheet>(sheets, sheetsCount));
}

// Document
KenoTarget* keno_Document_createElement(
    const KenoTarget* self,
    KenoStr localName) {
  return Out(In<Document>(self).createElement(In(localName)));
}
KenoTarget* keno_Document_createTextNode(
    const KenoTarget* self,
    KenoStr data) {
  return Out(In<Document>(self).createTextNode(In(data)));
}
KenoTarget* keno_Document_createDocumentFragment(const KenoTarget* self) {
  return Out(In<Document>(self).createDocumentFragment());
}
KenoTarget* keno_Document_documentElement(const KenoTarget* self) {
  return Out(In<Document>(self).documentElement());
}
KenoTarget* keno_Document_head(const KenoTarget* self) {
  return Out(In<Document>(self).head());
}
KenoTarget* keno_Document_body(const KenoTarget* self) {
  return Out(In<Document>(self).body());
}
void keno_Document_title(const KenoTarget* self, KenoStrSink result) {
  Out(In<Document>(self).title(), result);
}
void keno_Document_setTitle(const KenoTarget* self, KenoStr title) {
  In<Document>(self).setTitle(In(title));
}
KenoTarget* keno_Document_defaultView(const KenoTarget* self) {
  return Out(In<Document>(self).defaultView());
}
bool keno_Document_hasFocus(const KenoTarget* self) {
  return In<Document>(self).hasFocus();
}
KenoObject* keno_Document_createRange(const KenoTarget* self) {
  return Out(In<Document>(self).createRange());
}
KenoObject* keno_Document_getSelection(const KenoTarget* self) {
  return Out(In<Document>(self).getSelection());
}

// ShadowRoot
KenoTarget* keno_ShadowRoot_host(const KenoTarget* self) {
  return Out(In<ShadowRoot>(self).host());
}
void keno_ShadowRoot_mode(const KenoTarget* self, KenoStrSink result) {
  Out(In<ShadowRoot>(self).mode(), result);
}
bool keno_ShadowRoot_delegatesFocus(const KenoTarget* self) {
  return In<ShadowRoot>(self).delegatesFocus();
}
void keno_ShadowRoot_slotAssignment(
    const KenoTarget* self,
    KenoStrSink result) {
  Out(In<ShadowRoot>(self).slotAssignment(), result);
}
void keno_ShadowRoot_innerHTML(const KenoTarget* self, KenoStrSink result) {
  Out(In<ShadowRoot>(self).innerHTML(), result);
}
bool keno_ShadowRoot_setInnerHTML(const KenoTarget* self, KenoStr html) {
  return In<ShadowRoot>(self).setInnerHTML(In(html));
}

// HTMLTemplateElement
KenoTarget* keno_HTMLTemplateElement_content(const KenoTarget* self) {
  return Out(In<HTMLTemplateElement>(self).content());
}

// HTMLSlotElement
void keno_HTMLSlotElement_name(const KenoTarget* self, KenoStrSink result) {
  Out(In<HTMLSlotElement>(self).name(), result);
}
void keno_HTMLSlotElement_setName(const KenoTarget* self, KenoStr name) {
  In<HTMLSlotElement>(self).setName(In(name));
}
void keno_HTMLSlotElement_assignedNodes(
    const KenoTarget* self,
    bool flatten,
    KenoTargetSink result) {
  Out(In<HTMLSlotElement>(self).assignedNodes(flatten), result);
}
void keno_HTMLSlotElement_assignedElements(
    const KenoTarget* self,
    bool flatten,
    KenoTargetSink result) {
  Out(In<HTMLSlotElement>(self).assignedElements(flatten), result);
}
bool keno_HTMLSlotElement_assign(
    const KenoTarget* self,
    const KenoTarget* const* nodes,
    size_t nodesCount) {
  return In<HTMLSlotElement>(self).assign(InList<Node>(nodes, nodesCount));
}

// HTMLDialogElement
bool keno_HTMLDialogElement_open(const KenoTarget* self) {
  return In<HTMLDialogElement>(self).open();
}
bool keno_HTMLDialogElement_show(const KenoTarget* self) {
  return In<HTMLDialogElement>(self).show();
}
bool keno_HTMLDialogElement_showModal(const KenoTarget* self) {
  return In<HTMLDialogElement>(self).showModal();
}
void keno_HTMLDialogElement_close(const KenoTarget* self) {
  In<HTMLDialogElement>(self).close();
}
void keno_HTMLDialogElement_close_returnValue(
    const KenoTarget* self,
    KenoStr returnValue) {
  In<HTMLDialogElement>(self).close(In(returnValue));
}
void keno_HTMLDialogElement_requestClose(const KenoTarget* self) {
  In<HTMLDialogElement>(self).requestClose();
}
void keno_HTMLDialogElement_returnValue(
    const KenoTarget* self,
    KenoStrSink result) {
  Out(In<HTMLDialogElement>(self).returnValue(), result);
}
void keno_HTMLDialogElement_setReturnValue(
    const KenoTarget* self,
    KenoStr value) {
  In<HTMLDialogElement>(self).setReturnValue(In(value));
}
void keno_HTMLDialogElement_closedBy(
    const KenoTarget* self,
    KenoStrSink result) {
  Out(In<HTMLDialogElement>(self).closedBy(), result);
}
void keno_HTMLDialogElement_setClosedBy(
    const KenoTarget* self,
    KenoStr closedBy) {
  In<HTMLDialogElement>(self).setClosedBy(In(closedBy));
}

// Animation
void keno_Animation_id(const KenoTarget* self, KenoStrSink result) {
  Out(In<Animation>(self).id(), result);
}
void keno_Animation_setId(const KenoTarget* self, KenoStr id) {
  In<Animation>(self).setId(In(id));
}
void keno_Animation_playState(const KenoTarget* self, KenoStrSink result) {
  Out(In<Animation>(self).playState(), result);
}
bool keno_Animation_pending(const KenoTarget* self) {
  return In<Animation>(self).pending();
}
bool keno_Animation_currentTime(const KenoTarget* self, double* result) {
  return Out(In<Animation>(self).currentTime(), result);
}
bool keno_Animation_setCurrentTime(const KenoTarget* self, double time) {
  return In<Animation>(self).setCurrentTime(time);
}
double keno_Animation_playbackRate(const KenoTarget* self) {
  return In<Animation>(self).playbackRate();
}
bool keno_Animation_setPlaybackRate(const KenoTarget* self, double rate) {
  return In<Animation>(self).setPlaybackRate(rate);
}
bool keno_Animation_updatePlaybackRate(const KenoTarget* self, double rate) {
  return In<Animation>(self).updatePlaybackRate(rate);
}
bool keno_Animation_play(const KenoTarget* self) {
  return In<Animation>(self).play();
}
bool keno_Animation_pause(const KenoTarget* self) {
  return In<Animation>(self).pause();
}
bool keno_Animation_reverse(const KenoTarget* self) {
  return In<Animation>(self).reverse();
}
bool keno_Animation_finish(const KenoTarget* self) {
  return In<Animation>(self).finish();
}
void keno_Animation_cancel(const KenoTarget* self) {
  In<Animation>(self).cancel();
}
bool keno_Animation_commitStyles(const KenoTarget* self) {
  return In<Animation>(self).commitStyles();
}
void keno_Animation_persist(const KenoTarget* self) {
  In<Animation>(self).persist();
}
void keno_Animation_replaceState(const KenoTarget* self, KenoStrSink result) {
  Out(In<Animation>(self).replaceState(), result);
}

// Range
KenoTarget* keno_Range_startContainer(const KenoObject* self) {
  return Out(In<Range>(self).startContainer());
}
unsigned keno_Range_startOffset(const KenoObject* self) {
  return In<Range>(self).startOffset();
}
KenoTarget* keno_Range_endContainer(const KenoObject* self) {
  return Out(In<Range>(self).endContainer());
}
unsigned keno_Range_endOffset(const KenoObject* self) {
  return In<Range>(self).endOffset();
}
bool keno_Range_collapsed(const KenoObject* self) {
  return In<Range>(self).collapsed();
}
KenoTarget* keno_Range_commonAncestorContainer(const KenoObject* self) {
  return Out(In<Range>(self).commonAncestorContainer());
}
bool keno_Range_setStart(
    const KenoObject* self,
    const KenoTarget* node,
    unsigned offset) {
  return In<Range>(self).setStart(In<Node>(node), offset);
}
bool keno_Range_setEnd(
    const KenoObject* self,
    const KenoTarget* node,
    unsigned offset) {
  return In<Range>(self).setEnd(In<Node>(node), offset);
}
bool keno_Range_setStartBefore(
    const KenoObject* self,
    const KenoTarget* node) {
  return In<Range>(self).setStartBefore(In<Node>(node));
}
bool keno_Range_setStartAfter(
    const KenoObject* self,
    const KenoTarget* node) {
  return In<Range>(self).setStartAfter(In<Node>(node));
}
bool keno_Range_setEndBefore(const KenoObject* self, const KenoTarget* node) {
  return In<Range>(self).setEndBefore(In<Node>(node));
}
bool keno_Range_setEndAfter(const KenoObject* self, const KenoTarget* node) {
  return In<Range>(self).setEndAfter(In<Node>(node));
}
void keno_Range_collapse(const KenoObject* self, bool toStart) {
  In<Range>(self).collapse(toStart);
}
bool keno_Range_selectNode(const KenoObject* self, const KenoTarget* node) {
  return In<Range>(self).selectNode(In<Node>(node));
}
bool keno_Range_selectNodeContents(
    const KenoObject* self,
    const KenoTarget* node) {
  return In<Range>(self).selectNodeContents(In<Node>(node));
}
bool keno_Range_compareBoundaryPoints(
    const KenoObject* self,
    int how,
    const KenoObject* other,
    int* result) {
  return Out(In<Range>(self).compareBoundaryPoints(how, In<Range>(other)), result);
}
bool keno_Range_comparePoint(
    const KenoObject* self,
    const KenoTarget* node,
    unsigned offset,
    int* result) {
  return Out(In<Range>(self).comparePoint(In<Node>(node), offset), result);
}
bool keno_Range_isPointInRange(
    const KenoObject* self,
    const KenoTarget* node,
    unsigned offset) {
  return In<Range>(self).isPointInRange(In<Node>(node), offset);
}
bool keno_Range_intersectsNode(
    const KenoObject* self,
    const KenoTarget* node) {
  return In<Range>(self).intersectsNode(In<Node>(node));
}
bool keno_Range_deleteContents(const KenoObject* self) {
  return In<Range>(self).deleteContents();
}
KenoTarget* keno_Range_extractContents(const KenoObject* self) {
  return Out(In<Range>(self).extractContents());
}
KenoTarget* keno_Range_cloneContents(const KenoObject* self) {
  return Out(In<Range>(self).cloneContents());
}
bool keno_Range_insertNode(const KenoObject* self, const KenoTarget* node) {
  return In<Range>(self).insertNode(In<Node>(node));
}
bool keno_Range_surroundContents(
    const KenoObject* self,
    const KenoTarget* newParent) {
  return In<Range>(self).surroundContents(In<Node>(newParent));
}
KenoTarget* keno_Range_createContextualFragment(
    const KenoObject* self,
    KenoStr html) {
  return Out(In<Range>(self).createContextualFragment(In(html)));
}
KenoObject* keno_Range_cloneRange(const KenoObject* self) {
  return Out(In<Range>(self).cloneRange());
}
void keno_Range_toString(const KenoObject* self, KenoStrSink result) {
  Out(In<Range>(self).toString(), result);
}
KenoRect keno_Range_getBoundingClientRect(const KenoObject* self) {
  return Out(In<Range>(self).getBoundingClientRect());
}
void keno_Range_getClientRects(const KenoObject* self, KenoRectSink result) {
  Out(In<Range>(self).getClientRects(), result);
}

// Selection
KenoTarget* keno_Selection_anchorNode(const KenoObject* self) {
  return Out(In<Selection>(self).anchorNode());
}
unsigned keno_Selection_anchorOffset(const KenoObject* self) {
  return In<Selection>(self).anchorOffset();
}
KenoTarget* keno_Selection_focusNode(const KenoObject* self) {
  return Out(In<Selection>(self).focusNode());
}
unsigned keno_Selection_focusOffset(const KenoObject* self) {
  return In<Selection>(self).focusOffset();
}
bool keno_Selection_isCollapsed(const KenoObject* self) {
  return In<Selection>(self).isCollapsed();
}
unsigned keno_Selection_rangeCount(const KenoObject* self) {
  return In<Selection>(self).rangeCount();
}
void keno_Selection_type(const KenoObject* self, KenoStrSink result) {
  Out(In<Selection>(self).type(), result);
}
void keno_Selection_direction(const KenoObject* self, KenoStrSink result) {
  Out(In<Selection>(self).direction(), result);
}
void keno_Selection_toString(const KenoObject* self, KenoStrSink result) {
  Out(In<Selection>(self).toString(), result);
}
KenoObject* keno_Selection_getRangeAt(
    const KenoObject* self,
    unsigned index) {
  return Out(In<Selection>(self).getRangeAt(index));
}
void keno_Selection_addRange(
    const KenoObject* self,
    const KenoObject* range) {
  In<Selection>(self).addRange(In<Range>(range));
}
bool keno_Selection_removeRange(
    const KenoObject* self,
    const KenoObject* range) {
  return In<Selection>(self).removeRange(In<Range>(range));
}
void keno_Selection_removeAllRanges(const KenoObject* self) {
  In<Selection>(self).removeAllRanges();
}
bool keno_Selection_collapse(
    const KenoObject* self,
    const KenoTarget* node,
    unsigned offset) {
  return In<Selection>(self).collapse(In<Node>(node), offset);
}
bool keno_Selection_collapseToStart(const KenoObject* self) {
  return In<Selection>(self).collapseToStart();
}
bool keno_Selection_collapseToEnd(const KenoObject* self) {
  return In<Selection>(self).collapseToEnd();
}
bool keno_Selection_extend(
    const KenoObject* self,
    const KenoTarget* node,
    unsigned offset) {
  return In<Selection>(self).extend(In<Node>(node), offset);
}
bool keno_Selection_setBaseAndExtent(
    const KenoObject* self,
    const KenoTarget* anchor,
    unsigned anchorOffset,
    const KenoTarget* focus,
    unsigned focusOffset) {
  return In<Selection>(self).setBaseAndExtent(In<Node>(anchor), anchorOffset, In<Node>(focus), focusOffset);
}
bool keno_Selection_selectAllChildren(
    const KenoObject* self,
    const KenoTarget* node) {
  return In<Selection>(self).selectAllChildren(In<Node>(node));
}
bool keno_Selection_containsNode(
    const KenoObject* self,
    const KenoTarget* node,
    bool allowPartial) {
  return In<Selection>(self).containsNode(In<Node>(node), allowPartial);
}
void keno_Selection_deleteFromDocument(const KenoObject* self) {
  In<Selection>(self).deleteFromDocument();
}
void keno_Selection_modify(
    const KenoObject* self,
    KenoStr alter,
    KenoStr direction,
    KenoStr granularity) {
  In<Selection>(self).modify(In(alter), In(direction), In(granularity));
}

// File
void keno_File_name(const KenoObject* self, KenoStrSink result) {
  Out(In<File>(self).name(), result);
}
void keno_File_path(const KenoObject* self, KenoStrSink result) {
  Out(In<File>(self).path(), result);
}
void keno_File_type(const KenoObject* self, KenoStrSink result) {
  Out(In<File>(self).type(), result);
}
uint64_t keno_File_size(const KenoObject* self) {
  return In<File>(self).size();
}
double keno_File_lastModified(const KenoObject* self) {
  return In<File>(self).lastModified();
}

// DataTransfer
void keno_DataTransfer_dropEffect(
    const KenoObject* self,
    KenoStrSink result) {
  Out(In<DataTransfer>(self).dropEffect(), result);
}
void keno_DataTransfer_setDropEffect(const KenoObject* self, KenoStr effect) {
  In<DataTransfer>(self).setDropEffect(In(effect));
}
void keno_DataTransfer_effectAllowed(
    const KenoObject* self,
    KenoStrSink result) {
  Out(In<DataTransfer>(self).effectAllowed(), result);
}
void keno_DataTransfer_setEffectAllowed(
    const KenoObject* self,
    KenoStr effect) {
  In<DataTransfer>(self).setEffectAllowed(In(effect));
}
void keno_DataTransfer_types(const KenoObject* self, KenoStrSink result) {
  Out(In<DataTransfer>(self).types(), result);
}
void keno_DataTransfer_getData(
    const KenoObject* self,
    KenoStr format,
    KenoStrSink result) {
  Out(In<DataTransfer>(self).getData(In(format)), result);
}
void keno_DataTransfer_setData(
    const KenoObject* self,
    KenoStr format,
    KenoStr data) {
  In<DataTransfer>(self).setData(In(format), In(data));
}
void keno_DataTransfer_clearData(const KenoObject* self) {
  In<DataTransfer>(self).clearData();
}
void keno_DataTransfer_clearData_format(
    const KenoObject* self,
    KenoStr format) {
  In<DataTransfer>(self).clearData(In(format));
}
void keno_DataTransfer_setDragImage(
    const KenoObject* self,
    const KenoTarget* image,
    int x,
    int y) {
  In<DataTransfer>(self).setDragImage(In<Element>(image), x, y);
}
void keno_DataTransfer_files(const KenoObject* self, KenoObjectSink result) {
  Out(In<DataTransfer>(self).files(), result);
}

// FormControl
void keno_FormControl_name(const KenoTarget* self, KenoStrSink result) {
  Out(In<HTMLInputElement>(self).name(), result);
}
void keno_FormControl_setName(const KenoTarget* self, KenoStr name) {
  In<HTMLInputElement>(self).setName(In(name));
}
void keno_FormControl_type(const KenoTarget* self, KenoStrSink result) {
  Out(In<HTMLInputElement>(self).type(), result);
}
bool keno_FormControl_disabled(const KenoTarget* self) {
  return In<HTMLInputElement>(self).disabled();
}
void keno_FormControl_setDisabled(const KenoTarget* self, bool disabled) {
  In<HTMLInputElement>(self).setDisabled(disabled);
}
KenoTarget* keno_FormControl_form(const KenoTarget* self) {
  return Out(In<HTMLInputElement>(self).form());
}
bool keno_FormControl_willValidate(const KenoTarget* self) {
  return In<HTMLInputElement>(self).willValidate();
}
bool keno_FormControl_checkValidity(const KenoTarget* self) {
  return In<HTMLInputElement>(self).checkValidity();
}
bool keno_FormControl_reportValidity(const KenoTarget* self) {
  return In<HTMLInputElement>(self).reportValidity();
}
void keno_FormControl_validationMessage(
    const KenoTarget* self,
    KenoStrSink result) {
  Out(In<HTMLInputElement>(self).validationMessage(), result);
}
void keno_FormControl_setCustomValidity(
    const KenoTarget* self,
    KenoStr message) {
  In<HTMLInputElement>(self).setCustomValidity(In(message));
}

// TextControl
void keno_TextControl_value(const KenoTarget* self, KenoStrSink result) {
  Out(In<HTMLInputElement>(self).value(), result);
}
bool keno_TextControl_setValue(const KenoTarget* self, KenoStr value) {
  return In<HTMLInputElement>(self).setValue(In(value));
}
void keno_TextControl_defaultValue(
    const KenoTarget* self,
    KenoStrSink result) {
  Out(In<HTMLInputElement>(self).defaultValue(), result);
}
void keno_TextControl_setDefaultValue(const KenoTarget* self, KenoStr value) {
  In<HTMLInputElement>(self).setDefaultValue(In(value));
}
void keno_TextControl_placeholder(
    const KenoTarget* self,
    KenoStrSink result) {
  Out(In<HTMLInputElement>(self).placeholder(), result);
}
void keno_TextControl_setPlaceholder(const KenoTarget* self, KenoStr text) {
  In<HTMLInputElement>(self).setPlaceholder(In(text));
}
bool keno_TextControl_readOnly(const KenoTarget* self) {
  return In<HTMLInputElement>(self).readOnly();
}
void keno_TextControl_setReadOnly(const KenoTarget* self, bool readOnly) {
  In<HTMLInputElement>(self).setReadOnly(readOnly);
}
bool keno_TextControl_required(const KenoTarget* self) {
  return In<HTMLInputElement>(self).required();
}
void keno_TextControl_setRequired(const KenoTarget* self, bool required) {
  In<HTMLInputElement>(self).setRequired(required);
}
void keno_TextControl_select(const KenoTarget* self) {
  In<HTMLInputElement>(self).select();
}
bool keno_TextControl_selectionStart(
    const KenoTarget* self,
    unsigned* result) {
  return Out(In<HTMLInputElement>(self).selectionStart(), result);
}
bool keno_TextControl_selectionEnd(const KenoTarget* self, unsigned* result) {
  return Out(In<HTMLInputElement>(self).selectionEnd(), result);
}
bool keno_TextControl_setSelectionRange(
    const KenoTarget* self,
    unsigned start,
    unsigned end,
    KenoStr direction) {
  return In<HTMLInputElement>(self).setSelectionRange(start, end, In(direction));
}
bool keno_TextControl_setRangeText(
    const KenoTarget* self,
    KenoStr replacement) {
  return In<HTMLInputElement>(self).setRangeText(In(replacement));
}

// HTMLInputElement
void keno_HTMLInputElement_setType(const KenoTarget* self, KenoStr type) {
  In<HTMLInputElement>(self).setType(In(type));
}
bool keno_HTMLInputElement_checked(const KenoTarget* self) {
  return In<HTMLInputElement>(self).checked();
}
void keno_HTMLInputElement_setChecked(const KenoTarget* self, bool checked) {
  In<HTMLInputElement>(self).setChecked(checked);
}
bool keno_HTMLInputElement_indeterminate(const KenoTarget* self) {
  return In<HTMLInputElement>(self).indeterminate();
}
void keno_HTMLInputElement_setIndeterminate(
    const KenoTarget* self,
    bool indeterminate) {
  In<HTMLInputElement>(self).setIndeterminate(indeterminate);
}
double keno_HTMLInputElement_valueAsNumber(const KenoTarget* self) {
  return In<HTMLInputElement>(self).valueAsNumber();
}
bool keno_HTMLInputElement_setValueAsNumber(
    const KenoTarget* self,
    double value) {
  return In<HTMLInputElement>(self).setValueAsNumber(value);
}
void keno_HTMLInputElement_min(const KenoTarget* self, KenoStrSink result) {
  Out(In<HTMLInputElement>(self).min(), result);
}
void keno_HTMLInputElement_setMin(const KenoTarget* self, KenoStr min) {
  In<HTMLInputElement>(self).setMin(In(min));
}
void keno_HTMLInputElement_max(const KenoTarget* self, KenoStrSink result) {
  Out(In<HTMLInputElement>(self).max(), result);
}
void keno_HTMLInputElement_setMax(const KenoTarget* self, KenoStr max) {
  In<HTMLInputElement>(self).setMax(In(max));
}
void keno_HTMLInputElement_step(const KenoTarget* self, KenoStrSink result) {
  Out(In<HTMLInputElement>(self).step(), result);
}
void keno_HTMLInputElement_setStep(const KenoTarget* self, KenoStr step) {
  In<HTMLInputElement>(self).setStep(In(step));
}
bool keno_HTMLInputElement_stepUp(const KenoTarget* self, int n) {
  return In<HTMLInputElement>(self).stepUp(n);
}
bool keno_HTMLInputElement_stepDown(const KenoTarget* self, int n) {
  return In<HTMLInputElement>(self).stepDown(n);
}

// HTMLTextAreaElement
unsigned keno_HTMLTextAreaElement_textLength(const KenoTarget* self) {
  return In<HTMLTextAreaElement>(self).textLength();
}

// HTMLButtonElement
void keno_HTMLButtonElement_setType(const KenoTarget* self, KenoStr type) {
  In<HTMLButtonElement>(self).setType(In(type));
}
void keno_HTMLButtonElement_value(
    const KenoTarget* self,
    KenoStrSink result) {
  Out(In<HTMLButtonElement>(self).value(), result);
}
void keno_HTMLButtonElement_setValue(const KenoTarget* self, KenoStr value) {
  In<HTMLButtonElement>(self).setValue(In(value));
}

// HTMLSelectElement
void keno_HTMLSelectElement_value(
    const KenoTarget* self,
    KenoStrSink result) {
  Out(In<HTMLSelectElement>(self).value(), result);
}
void keno_HTMLSelectElement_setValue(const KenoTarget* self, KenoStr value) {
  In<HTMLSelectElement>(self).setValue(In(value));
}
int keno_HTMLSelectElement_selectedIndex(const KenoTarget* self) {
  return In<HTMLSelectElement>(self).selectedIndex();
}
void keno_HTMLSelectElement_setSelectedIndex(
    const KenoTarget* self,
    int index) {
  In<HTMLSelectElement>(self).setSelectedIndex(index);
}
void keno_HTMLSelectElement_options(
    const KenoTarget* self,
    KenoTargetSink result) {
  Out(In<HTMLSelectElement>(self).options(), result);
}
void keno_HTMLSelectElement_selectedOptions(
    const KenoTarget* self,
    KenoTargetSink result) {
  Out(In<HTMLSelectElement>(self).selectedOptions(), result);
}
unsigned keno_HTMLSelectElement_length(const KenoTarget* self) {
  return In<HTMLSelectElement>(self).length();
}
bool keno_HTMLSelectElement_multiple(const KenoTarget* self) {
  return In<HTMLSelectElement>(self).multiple();
}
void keno_HTMLSelectElement_setMultiple(
    const KenoTarget* self,
    bool multiple) {
  In<HTMLSelectElement>(self).setMultiple(multiple);
}
bool keno_HTMLSelectElement_required(const KenoTarget* self) {
  return In<HTMLSelectElement>(self).required();
}
void keno_HTMLSelectElement_setRequired(
    const KenoTarget* self,
    bool required) {
  In<HTMLSelectElement>(self).setRequired(required);
}

// HTMLOptionElement
void keno_HTMLOptionElement_value(
    const KenoTarget* self,
    KenoStrSink result) {
  Out(In<HTMLOptionElement>(self).value(), result);
}
void keno_HTMLOptionElement_setValue(const KenoTarget* self, KenoStr value) {
  In<HTMLOptionElement>(self).setValue(In(value));
}
void keno_HTMLOptionElement_text(const KenoTarget* self, KenoStrSink result) {
  Out(In<HTMLOptionElement>(self).text(), result);
}
void keno_HTMLOptionElement_setText(const KenoTarget* self, KenoStr text) {
  In<HTMLOptionElement>(self).setText(In(text));
}
void keno_HTMLOptionElement_label(
    const KenoTarget* self,
    KenoStrSink result) {
  Out(In<HTMLOptionElement>(self).label(), result);
}
int keno_HTMLOptionElement_index(const KenoTarget* self) {
  return In<HTMLOptionElement>(self).index();
}
bool keno_HTMLOptionElement_selected(const KenoTarget* self) {
  return In<HTMLOptionElement>(self).selected();
}
void keno_HTMLOptionElement_setSelected(
    const KenoTarget* self,
    bool selected) {
  In<HTMLOptionElement>(self).setSelected(selected);
}
bool keno_HTMLOptionElement_disabled(const KenoTarget* self) {
  return In<HTMLOptionElement>(self).disabled();
}
void keno_HTMLOptionElement_setDisabled(
    const KenoTarget* self,
    bool disabled) {
  In<HTMLOptionElement>(self).setDisabled(disabled);
}

// HTMLFormElement
void keno_HTMLFormElement_name(const KenoTarget* self, KenoStrSink result) {
  Out(In<HTMLFormElement>(self).name(), result);
}
void keno_HTMLFormElement_elements(
    const KenoTarget* self,
    KenoTargetSink result) {
  Out(In<HTMLFormElement>(self).elements(), result);
}
unsigned keno_HTMLFormElement_length(const KenoTarget* self) {
  return In<HTMLFormElement>(self).length();
}
bool keno_HTMLFormElement_requestSubmit(const KenoTarget* self) {
  return In<HTMLFormElement>(self).requestSubmit();
}
bool keno_HTMLFormElement_requestSubmit_submitter(
    const KenoTarget* self,
    const KenoTarget* submitter) {
  return In<HTMLFormElement>(self).requestSubmit(In<Element>(submitter));
}
void keno_HTMLFormElement_submit(const KenoTarget* self) {
  In<HTMLFormElement>(self).submit();
}
void keno_HTMLFormElement_reset(const KenoTarget* self) {
  In<HTMLFormElement>(self).reset();
}
bool keno_HTMLFormElement_checkValidity(const KenoTarget* self) {
  return In<HTMLFormElement>(self).checkValidity();
}
bool keno_HTMLFormElement_reportValidity(const KenoTarget* self) {
  return In<HTMLFormElement>(self).reportValidity();
}

// MediaQueryList
bool keno_MediaQueryList_matches(const KenoTarget* self) {
  return In<MediaQueryList>(self).matches();
}
void keno_MediaQueryList_media(const KenoTarget* self, KenoStrSink result) {
  Out(In<MediaQueryList>(self).media(), result);
}

// Clipboard
void keno_Clipboard_readText(const KenoTarget* self, KenoStrSink result) {
  Out(In<Window>(self).navigator().clipboard().readText(), result);
}
bool keno_Clipboard_writeText(const KenoTarget* self, KenoStr text) {
  return In<Window>(self).navigator().clipboard().writeText(In(text));
}

// Window
KenoTarget* keno_Window_document(const KenoTarget* self) {
  return Out(In<Window>(self).document());
}
int keno_Window_innerWidth(const KenoTarget* self) {
  return In<Window>(self).innerWidth();
}
int keno_Window_innerHeight(const KenoTarget* self) {
  return In<Window>(self).innerHeight();
}
int keno_Window_outerWidth(const KenoTarget* self) {
  return In<Window>(self).outerWidth();
}
int keno_Window_outerHeight(const KenoTarget* self) {
  return In<Window>(self).outerHeight();
}
double keno_Window_devicePixelRatio(const KenoTarget* self) {
  return In<Window>(self).devicePixelRatio();
}
double keno_Window_scrollX(const KenoTarget* self) {
  return In<Window>(self).scrollX();
}
double keno_Window_scrollY(const KenoTarget* self) {
  return In<Window>(self).scrollY();
}
bool keno_Window_scrollTo(const KenoTarget* self, double x, double y) {
  return In<Window>(self).scrollTo(x, y);
}
bool keno_Window_scrollTo_options(
    const KenoTarget* self,
    const KenoScrollToOptions* options) {
  return In<Window>(self).scrollTo(In(*options));
}
bool keno_Window_scrollBy(const KenoTarget* self, double x, double y) {
  return In<Window>(self).scrollBy(x, y);
}
bool keno_Window_scrollBy_options(
    const KenoTarget* self,
    const KenoScrollToOptions* options) {
  return In<Window>(self).scrollBy(In(*options));
}
KenoStyle* keno_Window_getComputedStyle(
    const KenoTarget* self,
    const KenoTarget* element,
    KenoStr pseudoElement) {
  return Out(In<Window>(self).getComputedStyle(In<Element>(element), In(pseudoElement)));
}
KenoTarget* keno_Window_matchMedia(const KenoTarget* self, KenoStr query) {
  return Out(In<Window>(self).matchMedia(In(query)));
}
KenoObject* keno_Window_getSelection(const KenoTarget* self) {
  return Out(In<Window>(self).getSelection());
}
void keno_Window_clearTimeout(const KenoTarget* self, int id) {
  In<Window>(self).clearTimeout(id);
}
void keno_Window_clearInterval(const KenoTarget* self, int id) {
  In<Window>(self).clearInterval(id);
}
void keno_Window_cancelAnimationFrame(const KenoTarget* self, int id) {
  In<Window>(self).cancelAnimationFrame(id);
}

// Checked casts: whether the object is of that class
bool keno_Event_isCustomEvent(const KenoEvent* self) {
  return static_cast<bool>(In<Event>(self).as<CustomEvent>());
}
bool keno_Event_isMouseEvent(const KenoEvent* self) {
  return static_cast<bool>(In<Event>(self).as<MouseEvent>());
}
bool keno_Event_isKeyboardEvent(const KenoEvent* self) {
  return static_cast<bool>(In<Event>(self).as<KeyboardEvent>());
}
bool keno_Event_isInputEvent(const KenoEvent* self) {
  return static_cast<bool>(In<Event>(self).as<InputEvent>());
}
bool keno_Event_isPointerEvent(const KenoEvent* self) {
  return static_cast<bool>(In<Event>(self).as<PointerEvent>());
}
bool keno_Event_isWheelEvent(const KenoEvent* self) {
  return static_cast<bool>(In<Event>(self).as<WheelEvent>());
}
bool keno_Event_isFocusEvent(const KenoEvent* self) {
  return static_cast<bool>(In<Event>(self).as<FocusEvent>());
}
bool keno_Event_isSubmitEvent(const KenoEvent* self) {
  return static_cast<bool>(In<Event>(self).as<SubmitEvent>());
}
bool keno_Event_isMediaQueryListEvent(const KenoEvent* self) {
  return static_cast<bool>(In<Event>(self).as<MediaQueryListEvent>());
}
bool keno_Event_isDragEvent(const KenoEvent* self) {
  return static_cast<bool>(In<Event>(self).as<DragEvent>());
}
bool keno_Event_isClipboardEvent(const KenoEvent* self) {
  return static_cast<bool>(In<Event>(self).as<ClipboardEvent>());
}
bool keno_Event_isToggleEvent(const KenoEvent* self) {
  return static_cast<bool>(In<Event>(self).as<ToggleEvent>());
}
bool keno_Event_isAnimationEvent(const KenoEvent* self) {
  return static_cast<bool>(In<Event>(self).as<AnimationEvent>());
}
bool keno_Event_isTransitionEvent(const KenoEvent* self) {
  return static_cast<bool>(In<Event>(self).as<TransitionEvent>());
}
bool keno_CSSRule_isCSSStyleRule(const KenoObject* self) {
  return static_cast<bool>(In<CSSRule>(self).as<CSSStyleRule>());
}
bool keno_EventTarget_isNode(const KenoTarget* self) {
  return static_cast<bool>(In<EventTarget>(self).as<Node>());
}
bool keno_EventTarget_isCharacterData(const KenoTarget* self) {
  return static_cast<bool>(In<EventTarget>(self).as<CharacterData>());
}
bool keno_EventTarget_isText(const KenoTarget* self) {
  return static_cast<bool>(In<EventTarget>(self).as<Text>());
}
bool keno_EventTarget_isElement(const KenoTarget* self) {
  return static_cast<bool>(In<EventTarget>(self).as<Element>());
}
bool keno_EventTarget_isDocumentFragment(const KenoTarget* self) {
  return static_cast<bool>(In<EventTarget>(self).as<DocumentFragment>());
}
bool keno_EventTarget_isDocument(const KenoTarget* self) {
  return static_cast<bool>(In<EventTarget>(self).as<Document>());
}
bool keno_EventTarget_isHTMLInputElement(const KenoTarget* self) {
  return static_cast<bool>(In<EventTarget>(self).as<HTMLInputElement>());
}
bool keno_EventTarget_isHTMLTextAreaElement(const KenoTarget* self) {
  return static_cast<bool>(In<EventTarget>(self).as<HTMLTextAreaElement>());
}
bool keno_EventTarget_isHTMLButtonElement(const KenoTarget* self) {
  return static_cast<bool>(In<EventTarget>(self).as<HTMLButtonElement>());
}
bool keno_EventTarget_isHTMLSelectElement(const KenoTarget* self) {
  return static_cast<bool>(In<EventTarget>(self).as<HTMLSelectElement>());
}
bool keno_EventTarget_isHTMLOptionElement(const KenoTarget* self) {
  return static_cast<bool>(In<EventTarget>(self).as<HTMLOptionElement>());
}
bool keno_EventTarget_isHTMLFormElement(const KenoTarget* self) {
  return static_cast<bool>(In<EventTarget>(self).as<HTMLFormElement>());
}
bool keno_EventTarget_isWindow(const KenoTarget* self) {
  return static_cast<bool>(In<EventTarget>(self).as<Window>());
}
bool keno_EventTarget_isMediaQueryList(const KenoTarget* self) {
  return static_cast<bool>(In<EventTarget>(self).as<MediaQueryList>());
}
bool keno_EventTarget_isShadowRoot(const KenoTarget* self) {
  return static_cast<bool>(In<EventTarget>(self).as<ShadowRoot>());
}
bool keno_EventTarget_isHTMLTemplateElement(const KenoTarget* self) {
  return static_cast<bool>(In<EventTarget>(self).as<HTMLTemplateElement>());
}
bool keno_EventTarget_isHTMLSlotElement(const KenoTarget* self) {
  return static_cast<bool>(In<EventTarget>(self).as<HTMLSlotElement>());
}
bool keno_EventTarget_isHTMLDialogElement(const KenoTarget* self) {
  return static_cast<bool>(In<EventTarget>(self).as<HTMLDialogElement>());
}
bool keno_EventTarget_isAnimation(const KenoTarget* self) {
  return static_cast<bool>(In<EventTarget>(self).as<Animation>());
}

}  // extern "C"
