// Copyright 2026 George Raftopoulos
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

// Generated from api/KenoApi.h by tools/gen_c_api.py. Don't edit.

// Included only by keno_c_api.h.

#ifndef KENOCHROME_DLL_KENO_C_API_DOM_H_
#define KENOCHROME_DLL_KENO_C_API_DOM_H_

// Identifies this exact set of functions and structs. keno_run() refuses a
// program that was compiled with different ones.
#define KENO_C_API_VERSION 0xE84C12E6u

// Options: the structs of the same names in KenoApi.h.

typedef struct KenoEventInit {
  bool bubbles;
  bool cancelable;
  bool composed;
} KenoEventInit;

typedef struct KenoAddEventListenerOptions {
  bool capture;
  bool once;
  const bool* passive;  // NULL: unset
} KenoAddEventListenerOptions;

typedef struct KenoFocusOptions {
  bool preventScroll;
  const bool* focusVisible;  // NULL: unset
} KenoFocusOptions;

typedef struct KenoScrollToOptions {
  const double* left;  // NULL: unset
  const double* top;  // NULL: unset
  KenoStr behavior;
} KenoScrollToOptions;

typedef struct KenoScrollIntoViewOptions {
  KenoStr behavior;
  KenoStr block;
  KenoStr inlinePosition;
} KenoScrollIntoViewOptions;

typedef struct KenoCSSStyleSheetInit {
  KenoStr media;
  bool disabled;
} KenoCSSStyleSheetInit;

typedef struct KenoKeyframeAnimationOptions {
  double duration;
  double delay;
  double endDelay;
  double iterations;
  double iterationStart;
  KenoStr easing;
  KenoStr direction;
  KenoStr fill;
  KenoStr composite;
  KenoStr id;
} KenoKeyframeAnimationOptions;

typedef struct KenoShadowRootInit {
  KenoStr mode;
  bool delegatesFocus;
  KenoStr slotAssignment;
  bool clonable;
  bool serializable;
} KenoShadowRootInit;

typedef struct KenoMutationObserverInit {
  bool childList;
  bool subtree;
  const bool* attributes;  // NULL: unset
  const bool* characterData;  // NULL: unset
  bool attributeOldValue;
  bool characterDataOldValue;
  const KenoStr* attributeFilter;
  size_t attributeFilterCount;
} KenoMutationObserverInit;

typedef struct KenoResizeObserverOptions {
  KenoStr box;
} KenoResizeObserverOptions;

typedef struct KenoIntersectionObserverInit {
  const KenoTarget* root;
  KenoStr rootMargin;
  const double* threshold;
  size_t thresholdCount;
} KenoIntersectionObserverInit;

// One function per method of KenoApi.h's classes: keno_Class_method().
#ifdef __cplusplus
extern "C" {
#endif

// Event
KENO_C_API void keno_Event_type(const KenoEvent* self, KenoStrSink result);
KENO_C_API KenoTarget* keno_Event_target(const KenoEvent* self);
KENO_C_API KenoTarget* keno_Event_currentTarget(const KenoEvent* self);
KENO_C_API bool keno_Event_bubbles(const KenoEvent* self);
KENO_C_API bool keno_Event_cancelable(const KenoEvent* self);
KENO_C_API bool keno_Event_defaultPrevented(const KenoEvent* self);
KENO_C_API int keno_Event_eventPhase(const KenoEvent* self);
KENO_C_API bool keno_Event_isTrusted(const KenoEvent* self);
KENO_C_API void keno_Event_preventDefault(const KenoEvent* self);
KENO_C_API void keno_Event_stopPropagation(const KenoEvent* self);
KENO_C_API void keno_Event_stopImmediatePropagation(const KenoEvent* self);

// MouseEvent
KENO_C_API double keno_MouseEvent_clientX(const KenoEvent* self);
KENO_C_API double keno_MouseEvent_clientY(const KenoEvent* self);
KENO_C_API double keno_MouseEvent_offsetX(const KenoEvent* self);
KENO_C_API double keno_MouseEvent_offsetY(const KenoEvent* self);
KENO_C_API double keno_MouseEvent_pageX(const KenoEvent* self);
KENO_C_API double keno_MouseEvent_pageY(const KenoEvent* self);
KENO_C_API double keno_MouseEvent_screenX(const KenoEvent* self);
KENO_C_API double keno_MouseEvent_screenY(const KenoEvent* self);
KENO_C_API int keno_MouseEvent_button(const KenoEvent* self);
KENO_C_API unsigned keno_MouseEvent_buttons(const KenoEvent* self);
KENO_C_API int keno_MouseEvent_detail(const KenoEvent* self);
KENO_C_API bool keno_MouseEvent_ctrlKey(const KenoEvent* self);
KENO_C_API bool keno_MouseEvent_shiftKey(const KenoEvent* self);
KENO_C_API bool keno_MouseEvent_altKey(const KenoEvent* self);
KENO_C_API bool keno_MouseEvent_metaKey(const KenoEvent* self);
KENO_C_API KenoTarget* keno_MouseEvent_relatedTarget(const KenoEvent* self);

// PointerEvent
KENO_C_API int keno_PointerEvent_pointerId(const KenoEvent* self);
KENO_C_API void keno_PointerEvent_pointerType(
    const KenoEvent* self,
    KenoStrSink result);
KENO_C_API bool keno_PointerEvent_isPrimary(const KenoEvent* self);
KENO_C_API double keno_PointerEvent_pressure(const KenoEvent* self);
KENO_C_API double keno_PointerEvent_width(const KenoEvent* self);
KENO_C_API double keno_PointerEvent_height(const KenoEvent* self);
KENO_C_API int keno_PointerEvent_tiltX(const KenoEvent* self);
KENO_C_API int keno_PointerEvent_tiltY(const KenoEvent* self);
KENO_C_API int keno_PointerEvent_twist(const KenoEvent* self);

// WheelEvent
KENO_C_API double keno_WheelEvent_deltaX(const KenoEvent* self);
KENO_C_API double keno_WheelEvent_deltaY(const KenoEvent* self);
KENO_C_API double keno_WheelEvent_deltaZ(const KenoEvent* self);
KENO_C_API unsigned keno_WheelEvent_deltaMode(const KenoEvent* self);

// FocusEvent
KENO_C_API KenoTarget* keno_FocusEvent_relatedTarget(const KenoEvent* self);

// SubmitEvent
KENO_C_API KenoTarget* keno_SubmitEvent_submitter(const KenoEvent* self);

// MediaQueryListEvent
KENO_C_API bool keno_MediaQueryListEvent_matches(const KenoEvent* self);
KENO_C_API void keno_MediaQueryListEvent_media(
    const KenoEvent* self,
    KenoStrSink result);

// KeyboardEvent
KENO_C_API void keno_KeyboardEvent_key(const KenoEvent* self, KenoStrSink result);
KENO_C_API void keno_KeyboardEvent_code(const KenoEvent* self, KenoStrSink result);
KENO_C_API bool keno_KeyboardEvent_repeat(const KenoEvent* self);
KENO_C_API bool keno_KeyboardEvent_isComposing(const KenoEvent* self);
KENO_C_API bool keno_KeyboardEvent_ctrlKey(const KenoEvent* self);
KENO_C_API bool keno_KeyboardEvent_shiftKey(const KenoEvent* self);
KENO_C_API bool keno_KeyboardEvent_altKey(const KenoEvent* self);
KENO_C_API bool keno_KeyboardEvent_metaKey(const KenoEvent* self);

// InputEvent
KENO_C_API void keno_InputEvent_data(const KenoEvent* self, KenoStrSink result);
KENO_C_API void keno_InputEvent_inputType(const KenoEvent* self, KenoStrSink result);
KENO_C_API bool keno_InputEvent_isComposing(const KenoEvent* self);

// DragEvent
KENO_C_API KenoObject* keno_DragEvent_dataTransfer(const KenoEvent* self);

// ClipboardEvent
KENO_C_API KenoObject* keno_ClipboardEvent_clipboardData(const KenoEvent* self);

// ToggleEvent
KENO_C_API void keno_ToggleEvent_oldState(const KenoEvent* self, KenoStrSink result);
KENO_C_API void keno_ToggleEvent_newState(const KenoEvent* self, KenoStrSink result);

// AnimationEvent
KENO_C_API void keno_AnimationEvent_animationName(
    const KenoEvent* self,
    KenoStrSink result);
KENO_C_API double keno_AnimationEvent_elapsedTime(const KenoEvent* self);
KENO_C_API void keno_AnimationEvent_pseudoElement(
    const KenoEvent* self,
    KenoStrSink result);

// TransitionEvent
KENO_C_API void keno_TransitionEvent_propertyName(
    const KenoEvent* self,
    KenoStrSink result);
KENO_C_API double keno_TransitionEvent_elapsedTime(const KenoEvent* self);
KENO_C_API void keno_TransitionEvent_pseudoElement(
    const KenoEvent* self,
    KenoStrSink result);

// EventTarget
KENO_C_API bool keno_EventTarget_dispatchEvent(
    const KenoTarget* self,
    const KenoEvent* event);

// Node
KENO_C_API unsigned short keno_Node_nodeType(const KenoTarget* self);
KENO_C_API void keno_Node_nodeName(const KenoTarget* self, KenoStrSink result);
KENO_C_API void keno_Node_textContent(const KenoTarget* self, KenoStrSink result);
KENO_C_API void keno_Node_setTextContent(const KenoTarget* self, KenoStr text);
KENO_C_API KenoTarget* keno_Node_parentNode(const KenoTarget* self);
KENO_C_API KenoTarget* keno_Node_parentElement(const KenoTarget* self);
KENO_C_API KenoTarget* keno_Node_ownerDocument(const KenoTarget* self);
KENO_C_API void keno_Node_childNodes(const KenoTarget* self, KenoTargetSink result);
KENO_C_API KenoTarget* keno_Node_firstChild(const KenoTarget* self);
KENO_C_API KenoTarget* keno_Node_lastChild(const KenoTarget* self);
KENO_C_API KenoTarget* keno_Node_previousSibling(const KenoTarget* self);
KENO_C_API KenoTarget* keno_Node_nextSibling(const KenoTarget* self);
KENO_C_API bool keno_Node_hasChildNodes(const KenoTarget* self);
KENO_C_API bool keno_Node_isConnected(const KenoTarget* self);
KENO_C_API bool keno_Node_contains(const KenoTarget* self, const KenoTarget* other);
KENO_C_API KenoTarget* keno_Node_appendChild(
    const KenoTarget* self,
    const KenoTarget* child);
KENO_C_API KenoTarget* keno_Node_insertBefore(
    const KenoTarget* self,
    const KenoTarget* node,
    const KenoTarget* child);
KENO_C_API KenoTarget* keno_Node_removeChild(
    const KenoTarget* self,
    const KenoTarget* child);
KENO_C_API KenoTarget* keno_Node_replaceChild(
    const KenoTarget* self,
    const KenoTarget* node,
    const KenoTarget* child);
KENO_C_API KenoTarget* keno_Node_cloneNode(const KenoTarget* self, bool deep);

// ParentNode
KENO_C_API void keno_ParentNode_children(const KenoTarget* self, KenoTargetSink result);
KENO_C_API KenoTarget* keno_ParentNode_firstElementChild(const KenoTarget* self);
KENO_C_API KenoTarget* keno_ParentNode_lastElementChild(const KenoTarget* self);
KENO_C_API unsigned keno_ParentNode_childElementCount(const KenoTarget* self);
KENO_C_API KenoTarget* keno_ParentNode_querySelector(
    const KenoTarget* self,
    KenoStr selectors);
KENO_C_API void keno_ParentNode_querySelectorAll(
    const KenoTarget* self,
    KenoStr selectors,
    KenoTargetSink result);
KENO_C_API bool keno_ParentNode_appendItems(
    const KenoTarget* self,
    const KenoNodeOrString* items,
    size_t itemsCount);
KENO_C_API bool keno_ParentNode_prependItems(
    const KenoTarget* self,
    const KenoNodeOrString* items,
    size_t itemsCount);
KENO_C_API bool keno_ParentNode_replaceChildrenItems(
    const KenoTarget* self,
    const KenoNodeOrString* items,
    size_t itemsCount);

// ChildNode
KENO_C_API void keno_ChildNode_remove(const KenoTarget* self);
KENO_C_API bool keno_ChildNode_beforeItems(
    const KenoTarget* self,
    const KenoNodeOrString* items,
    size_t itemsCount);
KENO_C_API bool keno_ChildNode_afterItems(
    const KenoTarget* self,
    const KenoNodeOrString* items,
    size_t itemsCount);
KENO_C_API bool keno_ChildNode_replaceWithItems(
    const KenoTarget* self,
    const KenoNodeOrString* items,
    size_t itemsCount);

// NonDocumentTypeChildNode
KENO_C_API KenoTarget* keno_NonDocumentTypeChildNode_previousElementSibling(
    const KenoTarget* self);
KENO_C_API KenoTarget* keno_NonDocumentTypeChildNode_nextElementSibling(
    const KenoTarget* self);

// NonElementParentNode
KENO_C_API KenoTarget* keno_NonElementParentNode_getElementById(
    const KenoTarget* self,
    KenoStr id);

// CharacterData
KENO_C_API void keno_CharacterData_data(const KenoTarget* self, KenoStrSink result);
KENO_C_API void keno_CharacterData_setData(const KenoTarget* self, KenoStr data);
KENO_C_API unsigned keno_CharacterData_length(const KenoTarget* self);

// CSSStyleDeclaration
KENO_C_API void keno_CSSStyleDeclaration_getPropertyValue(
    const KenoStyle* self,
    KenoStr property,
    KenoStrSink result);
KENO_C_API bool keno_CSSStyleDeclaration_setProperty(
    const KenoStyle* self,
    KenoStr property,
    KenoStr value,
    KenoStr priority);
KENO_C_API void keno_CSSStyleDeclaration_removeProperty(
    const KenoStyle* self,
    KenoStr property,
    KenoStrSink result);
KENO_C_API void keno_CSSStyleDeclaration_getPropertyPriority(
    const KenoStyle* self,
    KenoStr property,
    KenoStrSink result);
KENO_C_API unsigned keno_CSSStyleDeclaration_length(const KenoStyle* self);
KENO_C_API void keno_CSSStyleDeclaration_item(
    const KenoStyle* self,
    unsigned index,
    KenoStrSink result);
KENO_C_API void keno_CSSStyleDeclaration_cssText(
    const KenoStyle* self,
    KenoStrSink result);
KENO_C_API bool keno_CSSStyleDeclaration_setCssText(
    const KenoStyle* self,
    KenoStr cssText);

// DOMTokenList
KENO_C_API unsigned keno_DOMTokenList_length(const KenoTarget* self);
KENO_C_API void keno_DOMTokenList_item(
    const KenoTarget* self,
    unsigned index,
    KenoStrSink result);
KENO_C_API bool keno_DOMTokenList_contains(const KenoTarget* self, KenoStr token);
KENO_C_API bool keno_DOMTokenList_toggle(
    const KenoTarget* self,
    KenoStr token,
    const bool* force);
KENO_C_API bool keno_DOMTokenList_replace(
    const KenoTarget* self,
    KenoStr token,
    KenoStr newToken);
KENO_C_API void keno_DOMTokenList_value(const KenoTarget* self, KenoStrSink result);
KENO_C_API void keno_DOMTokenList_setValue(const KenoTarget* self, KenoStr value);
KENO_C_API bool keno_DOMTokenList_addTokens(
    const KenoTarget* self,
    const KenoStr* tokens,
    size_t tokensCount);
KENO_C_API bool keno_DOMTokenList_removeTokens(
    const KenoTarget* self,
    const KenoStr* tokens,
    size_t tokensCount);

// DOMStringMap
KENO_C_API bool keno_DOMStringMap_has(const KenoTarget* self, KenoStr name);
KENO_C_API void keno_DOMStringMap_get(
    const KenoTarget* self,
    KenoStr name,
    KenoStrSink result);
KENO_C_API bool keno_DOMStringMap_set(
    const KenoTarget* self,
    KenoStr name,
    KenoStr value);
KENO_C_API void keno_DOMStringMap_remove(const KenoTarget* self, KenoStr name);
KENO_C_API void keno_DOMStringMap_keys(const KenoTarget* self, KenoStrSink result);

// CSSRule
KENO_C_API int keno_CSSRule_type(const KenoObject* self);
KENO_C_API void keno_CSSRule_cssText(const KenoObject* self, KenoStrSink result);
KENO_C_API KenoObject* keno_CSSRule_parentRule(const KenoObject* self);
KENO_C_API KenoObject* keno_CSSRule_parentStyleSheet(const KenoObject* self);
KENO_C_API void keno_CSSRule_cssRules(const KenoObject* self, KenoObjectSink result);

// CSSStyleRule
KENO_C_API void keno_CSSStyleRule_selectorText(
    const KenoObject* self,
    KenoStrSink result);
KENO_C_API void keno_CSSStyleRule_setSelectorText(
    const KenoObject* self,
    KenoStr selector);
KENO_C_API KenoStyle* keno_CSSStyleRule_style(const KenoObject* self);

// CSSStyleSheet
KENO_C_API void keno_CSSStyleSheet_cssRules(
    const KenoObject* self,
    KenoObjectSink result);
KENO_C_API bool keno_CSSStyleSheet_insertRule(
    const KenoObject* self,
    KenoStr rule,
    unsigned index);
KENO_C_API bool keno_CSSStyleSheet_deleteRule(const KenoObject* self, unsigned index);
KENO_C_API bool keno_CSSStyleSheet_replaceSync(const KenoObject* self, KenoStr cssText);
KENO_C_API bool keno_CSSStyleSheet_disabled(const KenoObject* self);
KENO_C_API void keno_CSSStyleSheet_setDisabled(const KenoObject* self, bool disabled);
KENO_C_API KenoTarget* keno_CSSStyleSheet_ownerNode(const KenoObject* self);

// Element
KENO_C_API void keno_Element_tagName(const KenoTarget* self, KenoStrSink result);
KENO_C_API void keno_Element_id(const KenoTarget* self, KenoStrSink result);
KENO_C_API void keno_Element_setId(const KenoTarget* self, KenoStr id);
KENO_C_API void keno_Element_className(const KenoTarget* self, KenoStrSink result);
KENO_C_API void keno_Element_setClassName(const KenoTarget* self, KenoStr className);
KENO_C_API KenoStyle* keno_Element_style(const KenoTarget* self);
KENO_C_API void keno_Element_getAttribute(
    const KenoTarget* self,
    KenoStr name,
    KenoStrSink result);
KENO_C_API bool keno_Element_hasAttribute(const KenoTarget* self, KenoStr name);
KENO_C_API void keno_Element_getAttributeNames(
    const KenoTarget* self,
    KenoStrSink result);
KENO_C_API bool keno_Element_setAttribute(
    const KenoTarget* self,
    KenoStr name,
    KenoStr value);
KENO_C_API void keno_Element_removeAttribute(const KenoTarget* self, KenoStr name);
KENO_C_API bool keno_Element_toggleAttribute(
    const KenoTarget* self,
    KenoStr name,
    const bool* force);
KENO_C_API bool keno_Element_matches(const KenoTarget* self, KenoStr selectors);
KENO_C_API KenoTarget* keno_Element_closest(const KenoTarget* self, KenoStr selectors);
KENO_C_API void keno_Element_innerHTML(const KenoTarget* self, KenoStrSink result);
KENO_C_API bool keno_Element_setInnerHTML(const KenoTarget* self, KenoStr html);
KENO_C_API void keno_Element_outerHTML(const KenoTarget* self, KenoStrSink result);
KENO_C_API void keno_Element_focus(
    const KenoTarget* self,
    const KenoFocusOptions* options);
KENO_C_API void keno_Element_blur(const KenoTarget* self);
KENO_C_API void keno_Element_click(const KenoTarget* self);
KENO_C_API int keno_Element_tabIndex(const KenoTarget* self);
KENO_C_API void keno_Element_setTabIndex(const KenoTarget* self, int index);
KENO_C_API bool keno_Element_hidden(const KenoTarget* self);
KENO_C_API void keno_Element_setHidden(const KenoTarget* self, bool hidden);
KENO_C_API void keno_Element_innerText(const KenoTarget* self, KenoStrSink result);
KENO_C_API void keno_Element_setInnerText(const KenoTarget* self, KenoStr text);
KENO_C_API bool keno_Element_setPointerCapture(const KenoTarget* self, int pointerId);
KENO_C_API bool keno_Element_releasePointerCapture(
    const KenoTarget* self,
    int pointerId);
KENO_C_API bool keno_Element_hasPointerCapture(const KenoTarget* self, int pointerId);
KENO_C_API KenoRect keno_Element_getBoundingClientRect(const KenoTarget* self);
KENO_C_API void keno_Element_getClientRects(
    const KenoTarget* self,
    KenoRectSink result);
KENO_C_API int keno_Element_clientLeft(const KenoTarget* self);
KENO_C_API int keno_Element_clientTop(const KenoTarget* self);
KENO_C_API int keno_Element_clientWidth(const KenoTarget* self);
KENO_C_API int keno_Element_clientHeight(const KenoTarget* self);
KENO_C_API int keno_Element_offsetLeft(const KenoTarget* self);
KENO_C_API int keno_Element_offsetTop(const KenoTarget* self);
KENO_C_API int keno_Element_offsetWidth(const KenoTarget* self);
KENO_C_API int keno_Element_offsetHeight(const KenoTarget* self);
KENO_C_API KenoTarget* keno_Element_offsetParent(const KenoTarget* self);
KENO_C_API int keno_Element_scrollWidth(const KenoTarget* self);
KENO_C_API int keno_Element_scrollHeight(const KenoTarget* self);
KENO_C_API double keno_Element_scrollLeft(const KenoTarget* self);
KENO_C_API double keno_Element_scrollTop(const KenoTarget* self);
KENO_C_API void keno_Element_setScrollLeft(const KenoTarget* self, double left);
KENO_C_API void keno_Element_setScrollTop(const KenoTarget* self, double top);
KENO_C_API bool keno_Element_scrollTo(const KenoTarget* self, double x, double y);
KENO_C_API bool keno_Element_scrollTo_options(
    const KenoTarget* self,
    const KenoScrollToOptions* options);
KENO_C_API bool keno_Element_scrollBy(const KenoTarget* self, double x, double y);
KENO_C_API bool keno_Element_scrollBy_options(
    const KenoTarget* self,
    const KenoScrollToOptions* options);
KENO_C_API bool keno_Element_scrollIntoView(const KenoTarget* self, bool alignToTop);
KENO_C_API bool keno_Element_scrollIntoView_options(
    const KenoTarget* self,
    const KenoScrollIntoViewOptions* options);
KENO_C_API KenoTarget* keno_Element_attachShadow(
    const KenoTarget* self,
    const KenoShadowRootInit* options);
KENO_C_API KenoTarget* keno_Element_shadowRoot(const KenoTarget* self);
KENO_C_API void keno_Element_slot(const KenoTarget* self, KenoStrSink result);
KENO_C_API void keno_Element_setSlot(const KenoTarget* self, KenoStr name);
KENO_C_API KenoTarget* keno_Element_assignedSlot(const KenoTarget* self);
KENO_C_API void keno_Element_getAnimations(
    const KenoTarget* self,
    bool subtree,
    KenoTargetSink result);
KENO_C_API void keno_Element_popover(const KenoTarget* self, KenoStrSink result);
KENO_C_API void keno_Element_setPopover(const KenoTarget* self, KenoStr popover);
KENO_C_API bool keno_Element_showPopover(const KenoTarget* self);
KENO_C_API bool keno_Element_showPopover_source(
    const KenoTarget* self,
    const KenoTarget* source);
KENO_C_API bool keno_Element_hidePopover(const KenoTarget* self);
KENO_C_API bool keno_Element_togglePopover(const KenoTarget* self, const bool* force);

// DocumentOrShadowRoot
KENO_C_API KenoTarget* keno_DocumentOrShadowRoot_activeElement(const KenoTarget* self);
KENO_C_API KenoTarget* keno_DocumentOrShadowRoot_elementFromPoint(
    const KenoTarget* self,
    double x,
    double y);
KENO_C_API void keno_DocumentOrShadowRoot_elementsFromPoint(
    const KenoTarget* self,
    double x,
    double y,
    KenoTargetSink result);
KENO_C_API void keno_DocumentOrShadowRoot_styleSheets(
    const KenoTarget* self,
    KenoObjectSink result);
KENO_C_API void keno_DocumentOrShadowRoot_adoptedStyleSheets(
    const KenoTarget* self,
    KenoObjectSink result);
KENO_C_API bool keno_DocumentOrShadowRoot_setAdoptedStyleSheets(
    const KenoTarget* self,
    const KenoObject* const* sheets,
    size_t sheetsCount);

// Document
KENO_C_API KenoTarget* keno_Document_createElement(
    const KenoTarget* self,
    KenoStr localName);
KENO_C_API KenoTarget* keno_Document_createTextNode(
    const KenoTarget* self,
    KenoStr data);
KENO_C_API KenoTarget* keno_Document_createDocumentFragment(const KenoTarget* self);
KENO_C_API KenoTarget* keno_Document_documentElement(const KenoTarget* self);
KENO_C_API KenoTarget* keno_Document_head(const KenoTarget* self);
KENO_C_API KenoTarget* keno_Document_body(const KenoTarget* self);
KENO_C_API void keno_Document_title(const KenoTarget* self, KenoStrSink result);
KENO_C_API void keno_Document_setTitle(const KenoTarget* self, KenoStr title);
KENO_C_API KenoTarget* keno_Document_defaultView(const KenoTarget* self);
KENO_C_API bool keno_Document_hasFocus(const KenoTarget* self);
KENO_C_API KenoObject* keno_Document_createRange(const KenoTarget* self);
KENO_C_API KenoObject* keno_Document_getSelection(const KenoTarget* self);

// ShadowRoot
KENO_C_API KenoTarget* keno_ShadowRoot_host(const KenoTarget* self);
KENO_C_API void keno_ShadowRoot_mode(const KenoTarget* self, KenoStrSink result);
KENO_C_API bool keno_ShadowRoot_delegatesFocus(const KenoTarget* self);
KENO_C_API void keno_ShadowRoot_slotAssignment(
    const KenoTarget* self,
    KenoStrSink result);
KENO_C_API void keno_ShadowRoot_innerHTML(const KenoTarget* self, KenoStrSink result);
KENO_C_API bool keno_ShadowRoot_setInnerHTML(const KenoTarget* self, KenoStr html);

// HTMLTemplateElement
KENO_C_API KenoTarget* keno_HTMLTemplateElement_content(const KenoTarget* self);

// HTMLSlotElement
KENO_C_API void keno_HTMLSlotElement_name(const KenoTarget* self, KenoStrSink result);
KENO_C_API void keno_HTMLSlotElement_setName(const KenoTarget* self, KenoStr name);
KENO_C_API void keno_HTMLSlotElement_assignedNodes(
    const KenoTarget* self,
    bool flatten,
    KenoTargetSink result);
KENO_C_API void keno_HTMLSlotElement_assignedElements(
    const KenoTarget* self,
    bool flatten,
    KenoTargetSink result);
KENO_C_API bool keno_HTMLSlotElement_assign(
    const KenoTarget* self,
    const KenoTarget* const* nodes,
    size_t nodesCount);

// HTMLDialogElement
KENO_C_API bool keno_HTMLDialogElement_open(const KenoTarget* self);
KENO_C_API bool keno_HTMLDialogElement_show(const KenoTarget* self);
KENO_C_API bool keno_HTMLDialogElement_showModal(const KenoTarget* self);
KENO_C_API void keno_HTMLDialogElement_close(const KenoTarget* self);
KENO_C_API void keno_HTMLDialogElement_close_returnValue(
    const KenoTarget* self,
    KenoStr returnValue);
KENO_C_API void keno_HTMLDialogElement_requestClose(const KenoTarget* self);
KENO_C_API void keno_HTMLDialogElement_returnValue(
    const KenoTarget* self,
    KenoStrSink result);
KENO_C_API void keno_HTMLDialogElement_setReturnValue(
    const KenoTarget* self,
    KenoStr value);
KENO_C_API void keno_HTMLDialogElement_closedBy(
    const KenoTarget* self,
    KenoStrSink result);
KENO_C_API void keno_HTMLDialogElement_setClosedBy(
    const KenoTarget* self,
    KenoStr closedBy);

// Animation
KENO_C_API void keno_Animation_id(const KenoTarget* self, KenoStrSink result);
KENO_C_API void keno_Animation_setId(const KenoTarget* self, KenoStr id);
KENO_C_API void keno_Animation_playState(const KenoTarget* self, KenoStrSink result);
KENO_C_API bool keno_Animation_pending(const KenoTarget* self);
KENO_C_API bool keno_Animation_currentTime(const KenoTarget* self, double* result);
KENO_C_API bool keno_Animation_setCurrentTime(const KenoTarget* self, double time);
KENO_C_API double keno_Animation_playbackRate(const KenoTarget* self);
KENO_C_API bool keno_Animation_setPlaybackRate(const KenoTarget* self, double rate);
KENO_C_API bool keno_Animation_updatePlaybackRate(const KenoTarget* self, double rate);
KENO_C_API bool keno_Animation_play(const KenoTarget* self);
KENO_C_API bool keno_Animation_pause(const KenoTarget* self);
KENO_C_API bool keno_Animation_reverse(const KenoTarget* self);
KENO_C_API bool keno_Animation_finish(const KenoTarget* self);
KENO_C_API void keno_Animation_cancel(const KenoTarget* self);
KENO_C_API bool keno_Animation_commitStyles(const KenoTarget* self);
KENO_C_API void keno_Animation_persist(const KenoTarget* self);
KENO_C_API void keno_Animation_replaceState(const KenoTarget* self, KenoStrSink result);

// Range
KENO_C_API KenoTarget* keno_Range_startContainer(const KenoObject* self);
KENO_C_API unsigned keno_Range_startOffset(const KenoObject* self);
KENO_C_API KenoTarget* keno_Range_endContainer(const KenoObject* self);
KENO_C_API unsigned keno_Range_endOffset(const KenoObject* self);
KENO_C_API bool keno_Range_collapsed(const KenoObject* self);
KENO_C_API KenoTarget* keno_Range_commonAncestorContainer(const KenoObject* self);
KENO_C_API bool keno_Range_setStart(
    const KenoObject* self,
    const KenoTarget* node,
    unsigned offset);
KENO_C_API bool keno_Range_setEnd(
    const KenoObject* self,
    const KenoTarget* node,
    unsigned offset);
KENO_C_API bool keno_Range_setStartBefore(
    const KenoObject* self,
    const KenoTarget* node);
KENO_C_API bool keno_Range_setStartAfter(
    const KenoObject* self,
    const KenoTarget* node);
KENO_C_API bool keno_Range_setEndBefore(const KenoObject* self, const KenoTarget* node);
KENO_C_API bool keno_Range_setEndAfter(const KenoObject* self, const KenoTarget* node);
KENO_C_API void keno_Range_collapse(const KenoObject* self, bool toStart);
KENO_C_API bool keno_Range_selectNode(const KenoObject* self, const KenoTarget* node);
KENO_C_API bool keno_Range_selectNodeContents(
    const KenoObject* self,
    const KenoTarget* node);
KENO_C_API bool keno_Range_compareBoundaryPoints(
    const KenoObject* self,
    int how,
    const KenoObject* other,
    int* result);
KENO_C_API bool keno_Range_comparePoint(
    const KenoObject* self,
    const KenoTarget* node,
    unsigned offset,
    int* result);
KENO_C_API bool keno_Range_isPointInRange(
    const KenoObject* self,
    const KenoTarget* node,
    unsigned offset);
KENO_C_API bool keno_Range_intersectsNode(
    const KenoObject* self,
    const KenoTarget* node);
KENO_C_API bool keno_Range_deleteContents(const KenoObject* self);
KENO_C_API KenoTarget* keno_Range_extractContents(const KenoObject* self);
KENO_C_API KenoTarget* keno_Range_cloneContents(const KenoObject* self);
KENO_C_API bool keno_Range_insertNode(const KenoObject* self, const KenoTarget* node);
KENO_C_API bool keno_Range_surroundContents(
    const KenoObject* self,
    const KenoTarget* newParent);
KENO_C_API KenoTarget* keno_Range_createContextualFragment(
    const KenoObject* self,
    KenoStr html);
KENO_C_API KenoObject* keno_Range_cloneRange(const KenoObject* self);
KENO_C_API void keno_Range_toString(const KenoObject* self, KenoStrSink result);
KENO_C_API KenoRect keno_Range_getBoundingClientRect(const KenoObject* self);
KENO_C_API void keno_Range_getClientRects(const KenoObject* self, KenoRectSink result);

// Selection
KENO_C_API KenoTarget* keno_Selection_anchorNode(const KenoObject* self);
KENO_C_API unsigned keno_Selection_anchorOffset(const KenoObject* self);
KENO_C_API KenoTarget* keno_Selection_focusNode(const KenoObject* self);
KENO_C_API unsigned keno_Selection_focusOffset(const KenoObject* self);
KENO_C_API bool keno_Selection_isCollapsed(const KenoObject* self);
KENO_C_API unsigned keno_Selection_rangeCount(const KenoObject* self);
KENO_C_API void keno_Selection_type(const KenoObject* self, KenoStrSink result);
KENO_C_API void keno_Selection_direction(const KenoObject* self, KenoStrSink result);
KENO_C_API void keno_Selection_toString(const KenoObject* self, KenoStrSink result);
KENO_C_API KenoObject* keno_Selection_getRangeAt(
    const KenoObject* self,
    unsigned index);
KENO_C_API void keno_Selection_addRange(
    const KenoObject* self,
    const KenoObject* range);
KENO_C_API bool keno_Selection_removeRange(
    const KenoObject* self,
    const KenoObject* range);
KENO_C_API void keno_Selection_removeAllRanges(const KenoObject* self);
KENO_C_API bool keno_Selection_collapse(
    const KenoObject* self,
    const KenoTarget* node,
    unsigned offset);
KENO_C_API bool keno_Selection_collapseToStart(const KenoObject* self);
KENO_C_API bool keno_Selection_collapseToEnd(const KenoObject* self);
KENO_C_API bool keno_Selection_extend(
    const KenoObject* self,
    const KenoTarget* node,
    unsigned offset);
KENO_C_API bool keno_Selection_setBaseAndExtent(
    const KenoObject* self,
    const KenoTarget* anchor,
    unsigned anchorOffset,
    const KenoTarget* focus,
    unsigned focusOffset);
KENO_C_API bool keno_Selection_selectAllChildren(
    const KenoObject* self,
    const KenoTarget* node);
KENO_C_API bool keno_Selection_containsNode(
    const KenoObject* self,
    const KenoTarget* node,
    bool allowPartial);
KENO_C_API void keno_Selection_deleteFromDocument(const KenoObject* self);
KENO_C_API void keno_Selection_modify(
    const KenoObject* self,
    KenoStr alter,
    KenoStr direction,
    KenoStr granularity);

// File
KENO_C_API void keno_File_name(const KenoObject* self, KenoStrSink result);
KENO_C_API void keno_File_path(const KenoObject* self, KenoStrSink result);
KENO_C_API void keno_File_type(const KenoObject* self, KenoStrSink result);
KENO_C_API uint64_t keno_File_size(const KenoObject* self);
KENO_C_API double keno_File_lastModified(const KenoObject* self);

// DataTransfer
KENO_C_API void keno_DataTransfer_dropEffect(
    const KenoObject* self,
    KenoStrSink result);
KENO_C_API void keno_DataTransfer_setDropEffect(const KenoObject* self, KenoStr effect);
KENO_C_API void keno_DataTransfer_effectAllowed(
    const KenoObject* self,
    KenoStrSink result);
KENO_C_API void keno_DataTransfer_setEffectAllowed(
    const KenoObject* self,
    KenoStr effect);
KENO_C_API void keno_DataTransfer_types(const KenoObject* self, KenoStrSink result);
KENO_C_API void keno_DataTransfer_getData(
    const KenoObject* self,
    KenoStr format,
    KenoStrSink result);
KENO_C_API void keno_DataTransfer_setData(
    const KenoObject* self,
    KenoStr format,
    KenoStr data);
KENO_C_API void keno_DataTransfer_clearData(const KenoObject* self);
KENO_C_API void keno_DataTransfer_clearData_format(
    const KenoObject* self,
    KenoStr format);
KENO_C_API void keno_DataTransfer_setDragImage(
    const KenoObject* self,
    const KenoTarget* image,
    int x,
    int y);
KENO_C_API void keno_DataTransfer_files(const KenoObject* self, KenoObjectSink result);

// FormControl
KENO_C_API void keno_FormControl_name(const KenoTarget* self, KenoStrSink result);
KENO_C_API void keno_FormControl_setName(const KenoTarget* self, KenoStr name);
KENO_C_API void keno_FormControl_type(const KenoTarget* self, KenoStrSink result);
KENO_C_API bool keno_FormControl_disabled(const KenoTarget* self);
KENO_C_API void keno_FormControl_setDisabled(const KenoTarget* self, bool disabled);
KENO_C_API KenoTarget* keno_FormControl_form(const KenoTarget* self);
KENO_C_API bool keno_FormControl_willValidate(const KenoTarget* self);
KENO_C_API bool keno_FormControl_checkValidity(const KenoTarget* self);
KENO_C_API bool keno_FormControl_reportValidity(const KenoTarget* self);
KENO_C_API void keno_FormControl_validationMessage(
    const KenoTarget* self,
    KenoStrSink result);
KENO_C_API void keno_FormControl_setCustomValidity(
    const KenoTarget* self,
    KenoStr message);

// TextControl
KENO_C_API void keno_TextControl_value(const KenoTarget* self, KenoStrSink result);
KENO_C_API bool keno_TextControl_setValue(const KenoTarget* self, KenoStr value);
KENO_C_API void keno_TextControl_defaultValue(
    const KenoTarget* self,
    KenoStrSink result);
KENO_C_API void keno_TextControl_setDefaultValue(const KenoTarget* self, KenoStr value);
KENO_C_API void keno_TextControl_placeholder(
    const KenoTarget* self,
    KenoStrSink result);
KENO_C_API void keno_TextControl_setPlaceholder(const KenoTarget* self, KenoStr text);
KENO_C_API bool keno_TextControl_readOnly(const KenoTarget* self);
KENO_C_API void keno_TextControl_setReadOnly(const KenoTarget* self, bool readOnly);
KENO_C_API bool keno_TextControl_required(const KenoTarget* self);
KENO_C_API void keno_TextControl_setRequired(const KenoTarget* self, bool required);
KENO_C_API void keno_TextControl_select(const KenoTarget* self);
KENO_C_API bool keno_TextControl_selectionStart(
    const KenoTarget* self,
    unsigned* result);
KENO_C_API bool keno_TextControl_selectionEnd(const KenoTarget* self, unsigned* result);
KENO_C_API bool keno_TextControl_setSelectionRange(
    const KenoTarget* self,
    unsigned start,
    unsigned end,
    KenoStr direction);
KENO_C_API bool keno_TextControl_setRangeText(
    const KenoTarget* self,
    KenoStr replacement);

// HTMLInputElement
KENO_C_API void keno_HTMLInputElement_setType(const KenoTarget* self, KenoStr type);
KENO_C_API bool keno_HTMLInputElement_checked(const KenoTarget* self);
KENO_C_API void keno_HTMLInputElement_setChecked(const KenoTarget* self, bool checked);
KENO_C_API bool keno_HTMLInputElement_indeterminate(const KenoTarget* self);
KENO_C_API void keno_HTMLInputElement_setIndeterminate(
    const KenoTarget* self,
    bool indeterminate);
KENO_C_API double keno_HTMLInputElement_valueAsNumber(const KenoTarget* self);
KENO_C_API bool keno_HTMLInputElement_setValueAsNumber(
    const KenoTarget* self,
    double value);
KENO_C_API void keno_HTMLInputElement_min(const KenoTarget* self, KenoStrSink result);
KENO_C_API void keno_HTMLInputElement_setMin(const KenoTarget* self, KenoStr min);
KENO_C_API void keno_HTMLInputElement_max(const KenoTarget* self, KenoStrSink result);
KENO_C_API void keno_HTMLInputElement_setMax(const KenoTarget* self, KenoStr max);
KENO_C_API void keno_HTMLInputElement_step(const KenoTarget* self, KenoStrSink result);
KENO_C_API void keno_HTMLInputElement_setStep(const KenoTarget* self, KenoStr step);
KENO_C_API bool keno_HTMLInputElement_stepUp(const KenoTarget* self, int n);
KENO_C_API bool keno_HTMLInputElement_stepDown(const KenoTarget* self, int n);

// HTMLTextAreaElement
KENO_C_API unsigned keno_HTMLTextAreaElement_textLength(const KenoTarget* self);

// HTMLButtonElement
KENO_C_API void keno_HTMLButtonElement_setType(const KenoTarget* self, KenoStr type);
KENO_C_API void keno_HTMLButtonElement_value(
    const KenoTarget* self,
    KenoStrSink result);
KENO_C_API void keno_HTMLButtonElement_setValue(const KenoTarget* self, KenoStr value);

// HTMLSelectElement
KENO_C_API void keno_HTMLSelectElement_value(
    const KenoTarget* self,
    KenoStrSink result);
KENO_C_API void keno_HTMLSelectElement_setValue(const KenoTarget* self, KenoStr value);
KENO_C_API int keno_HTMLSelectElement_selectedIndex(const KenoTarget* self);
KENO_C_API void keno_HTMLSelectElement_setSelectedIndex(
    const KenoTarget* self,
    int index);
KENO_C_API void keno_HTMLSelectElement_options(
    const KenoTarget* self,
    KenoTargetSink result);
KENO_C_API void keno_HTMLSelectElement_selectedOptions(
    const KenoTarget* self,
    KenoTargetSink result);
KENO_C_API unsigned keno_HTMLSelectElement_length(const KenoTarget* self);
KENO_C_API bool keno_HTMLSelectElement_multiple(const KenoTarget* self);
KENO_C_API void keno_HTMLSelectElement_setMultiple(
    const KenoTarget* self,
    bool multiple);
KENO_C_API bool keno_HTMLSelectElement_required(const KenoTarget* self);
KENO_C_API void keno_HTMLSelectElement_setRequired(
    const KenoTarget* self,
    bool required);

// HTMLOptionElement
KENO_C_API void keno_HTMLOptionElement_value(
    const KenoTarget* self,
    KenoStrSink result);
KENO_C_API void keno_HTMLOptionElement_setValue(const KenoTarget* self, KenoStr value);
KENO_C_API void keno_HTMLOptionElement_text(const KenoTarget* self, KenoStrSink result);
KENO_C_API void keno_HTMLOptionElement_setText(const KenoTarget* self, KenoStr text);
KENO_C_API void keno_HTMLOptionElement_label(
    const KenoTarget* self,
    KenoStrSink result);
KENO_C_API int keno_HTMLOptionElement_index(const KenoTarget* self);
KENO_C_API bool keno_HTMLOptionElement_selected(const KenoTarget* self);
KENO_C_API void keno_HTMLOptionElement_setSelected(
    const KenoTarget* self,
    bool selected);
KENO_C_API bool keno_HTMLOptionElement_disabled(const KenoTarget* self);
KENO_C_API void keno_HTMLOptionElement_setDisabled(
    const KenoTarget* self,
    bool disabled);

// HTMLFormElement
KENO_C_API void keno_HTMLFormElement_name(const KenoTarget* self, KenoStrSink result);
KENO_C_API void keno_HTMLFormElement_elements(
    const KenoTarget* self,
    KenoTargetSink result);
KENO_C_API unsigned keno_HTMLFormElement_length(const KenoTarget* self);
KENO_C_API bool keno_HTMLFormElement_requestSubmit(const KenoTarget* self);
KENO_C_API bool keno_HTMLFormElement_requestSubmit_submitter(
    const KenoTarget* self,
    const KenoTarget* submitter);
KENO_C_API void keno_HTMLFormElement_submit(const KenoTarget* self);
KENO_C_API void keno_HTMLFormElement_reset(const KenoTarget* self);
KENO_C_API bool keno_HTMLFormElement_checkValidity(const KenoTarget* self);
KENO_C_API bool keno_HTMLFormElement_reportValidity(const KenoTarget* self);

// MediaQueryList
KENO_C_API bool keno_MediaQueryList_matches(const KenoTarget* self);
KENO_C_API void keno_MediaQueryList_media(const KenoTarget* self, KenoStrSink result);

// Clipboard
KENO_C_API void keno_Clipboard_readText(const KenoTarget* self, KenoStrSink result);
KENO_C_API bool keno_Clipboard_writeText(const KenoTarget* self, KenoStr text);

// Window
KENO_C_API KenoTarget* keno_Window_document(const KenoTarget* self);
KENO_C_API int keno_Window_innerWidth(const KenoTarget* self);
KENO_C_API int keno_Window_innerHeight(const KenoTarget* self);
KENO_C_API int keno_Window_outerWidth(const KenoTarget* self);
KENO_C_API int keno_Window_outerHeight(const KenoTarget* self);
KENO_C_API double keno_Window_devicePixelRatio(const KenoTarget* self);
KENO_C_API double keno_Window_scrollX(const KenoTarget* self);
KENO_C_API double keno_Window_scrollY(const KenoTarget* self);
KENO_C_API bool keno_Window_scrollTo(const KenoTarget* self, double x, double y);
KENO_C_API bool keno_Window_scrollTo_options(
    const KenoTarget* self,
    const KenoScrollToOptions* options);
KENO_C_API bool keno_Window_scrollBy(const KenoTarget* self, double x, double y);
KENO_C_API bool keno_Window_scrollBy_options(
    const KenoTarget* self,
    const KenoScrollToOptions* options);
KENO_C_API KenoStyle* keno_Window_getComputedStyle(
    const KenoTarget* self,
    const KenoTarget* element,
    KenoStr pseudoElement);
KENO_C_API KenoTarget* keno_Window_matchMedia(const KenoTarget* self, KenoStr query);
KENO_C_API KenoObject* keno_Window_getSelection(const KenoTarget* self);
KENO_C_API void keno_Window_clearTimeout(const KenoTarget* self, int id);
KENO_C_API void keno_Window_clearInterval(const KenoTarget* self, int id);
KENO_C_API void keno_Window_cancelAnimationFrame(const KenoTarget* self, int id);

// Checked casts: whether the object is of that class
KENO_C_API bool keno_Event_isCustomEvent(const KenoEvent* self);
KENO_C_API bool keno_Event_isMouseEvent(const KenoEvent* self);
KENO_C_API bool keno_Event_isKeyboardEvent(const KenoEvent* self);
KENO_C_API bool keno_Event_isInputEvent(const KenoEvent* self);
KENO_C_API bool keno_Event_isPointerEvent(const KenoEvent* self);
KENO_C_API bool keno_Event_isWheelEvent(const KenoEvent* self);
KENO_C_API bool keno_Event_isFocusEvent(const KenoEvent* self);
KENO_C_API bool keno_Event_isSubmitEvent(const KenoEvent* self);
KENO_C_API bool keno_Event_isMediaQueryListEvent(const KenoEvent* self);
KENO_C_API bool keno_Event_isDragEvent(const KenoEvent* self);
KENO_C_API bool keno_Event_isClipboardEvent(const KenoEvent* self);
KENO_C_API bool keno_Event_isToggleEvent(const KenoEvent* self);
KENO_C_API bool keno_Event_isAnimationEvent(const KenoEvent* self);
KENO_C_API bool keno_Event_isTransitionEvent(const KenoEvent* self);
KENO_C_API bool keno_CSSRule_isCSSStyleRule(const KenoObject* self);
KENO_C_API bool keno_EventTarget_isNode(const KenoTarget* self);
KENO_C_API bool keno_EventTarget_isCharacterData(const KenoTarget* self);
KENO_C_API bool keno_EventTarget_isText(const KenoTarget* self);
KENO_C_API bool keno_EventTarget_isElement(const KenoTarget* self);
KENO_C_API bool keno_EventTarget_isDocumentFragment(const KenoTarget* self);
KENO_C_API bool keno_EventTarget_isDocument(const KenoTarget* self);
KENO_C_API bool keno_EventTarget_isHTMLInputElement(const KenoTarget* self);
KENO_C_API bool keno_EventTarget_isHTMLTextAreaElement(const KenoTarget* self);
KENO_C_API bool keno_EventTarget_isHTMLButtonElement(const KenoTarget* self);
KENO_C_API bool keno_EventTarget_isHTMLSelectElement(const KenoTarget* self);
KENO_C_API bool keno_EventTarget_isHTMLOptionElement(const KenoTarget* self);
KENO_C_API bool keno_EventTarget_isHTMLFormElement(const KenoTarget* self);
KENO_C_API bool keno_EventTarget_isWindow(const KenoTarget* self);
KENO_C_API bool keno_EventTarget_isMediaQueryList(const KenoTarget* self);
KENO_C_API bool keno_EventTarget_isShadowRoot(const KenoTarget* self);
KENO_C_API bool keno_EventTarget_isHTMLTemplateElement(const KenoTarget* self);
KENO_C_API bool keno_EventTarget_isHTMLSlotElement(const KenoTarget* self);
KENO_C_API bool keno_EventTarget_isHTMLDialogElement(const KenoTarget* self);
KENO_C_API bool keno_EventTarget_isAnimation(const KenoTarget* self);

#ifdef __cplusplus
}  // extern "C"
#endif

#endif  // KENOCHROME_DLL_KENO_C_API_DOM_H_
