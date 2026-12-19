# Copyright 2026 George Raftopoulos
# Use of this source code is governed by a BSD-style license that can be
# found in the LICENSE file.
"""Generates FEATURE_CHECKLIST.md: every DOM feature that JavaScript can use,
read from Blink's own WebIDL database, with an MDN link and kenochrome's status.

Run it from the kenochrome folder of a full checkout after a build (it needs
out/Default/gen/.../web_idl_database.pickle):

  ..\\third_party\\cpython3\\host\\bin\\python3.exe tools\\gen_feature_checklist.py

The status column comes from SUPPORTED below; update it as kenochrome's API grows.
"""

import argparse
import collections
import os
import sys

KENO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.dirname(KENO)
sys.path.insert(0, os.path.join(SRC, "third_party/blink/renderer/bindings/scripts"))
sys.path.insert(0, os.path.join(SRC, "third_party/blink/renderer/build/scripts"))
sys.path.insert(0, os.path.join(SRC, "third_party"))
sys.path.insert(0, os.path.join(SRC, "third_party/pyjson5/src"))
import json5  # noqa: E402
import web_idl  # noqa: E402

MDN = "https://developer.mozilla.org/en-US/docs/Web/API/"

# Sections, in order: (title, Blink folders whose interfaces belong to it).
SECTIONS = [
    ("DOM core", ["core/dom"]),
    ("Events", ["core/events"]),
    ("HTML elements", ["core/html"]),
    ("CSS object model", ["core/css"]),
    ("SVG", ["core/svg"]),
    ("MathML", ["core/mathml"]),
    ("Geometry", ["core/geometry"]),
    ("Editing, ranges and selection", ["core/editing", "core/clipboard"]),
    ("Animation", ["core/animation"]),
    ("Layout and observers",
     ["core/layout", "core/resize_observer", "core/intersection_observer"]),
    ("Fullscreen and view transitions",
     ["core/fullscreen", "core/view_transition"]),
    ("Parsing and serialization", ["core/xml"]),
    ("Window", []),  # The Window interface itself.
]
# Members added by these folders are left out, even on included interfaces.
EXCLUDED_MEMBER_DIRS = ("modules/", "core/testing")
FIRST = ["EventTarget", "Node", "Element", "Document", "Event", "HTMLElement",
         "CSSStyleDeclaration"]

# kenochrome's current API (api/KenoApi.h). Value: None = full support, or a
# note for partial support.
SUPPORTED = {
    # Events
    "Event.constructor": None,
    "Event.type": None,
    "Event.target": None,
    "Event.currentTarget": None,
    "Event.bubbles": None,
    "Event.cancelable": None,
    "Event.defaultPrevented": None,
    "Event.eventPhase": None,
    "Event.isTrusted": None,
    "Event.preventDefault": None,
    "Event.stopPropagation": None,
    "Event.stopImmediatePropagation": None,
    "CustomEvent.constructor": "detail is any C++ value (std::any)",
    "CustomEvent.detail": "a C++ std::any",
    "MouseEvent.clientX": None,
    "MouseEvent.clientY": None,
    "MouseEvent.offsetX": None,
    "MouseEvent.offsetY": None,
    "MouseEvent.pageX": None,
    "MouseEvent.pageY": None,
    "MouseEvent.screenX": None,
    "MouseEvent.screenY": None,
    "MouseEvent.button": None,
    "MouseEvent.buttons": None,
    "MouseEvent.ctrlKey": None,
    "MouseEvent.shiftKey": None,
    "MouseEvent.altKey": None,
    "MouseEvent.metaKey": None,
    "UIEvent.detail": "on MouseEvent only",
    "MouseEvent.relatedTarget": None,
    **{f"PointerEvent.{m}": None
       for m in ("pointerId", "pointerType", "isPrimary", "pressure", "width",
                 "height", "tiltX", "tiltY", "twist")},
    **{f"WheelEvent.{m}": None
       for m in ("deltaX", "deltaY", "deltaZ", "deltaMode")},
    "FocusEvent.relatedTarget": None,
    "SubmitEvent.submitter": None,
    "MediaQueryListEvent.matches": None,
    "MediaQueryListEvent.media": None,
    "KeyboardEvent.key": None,
    "KeyboardEvent.code": None,
    "KeyboardEvent.repeat": None,
    "KeyboardEvent.isComposing": None,
    "KeyboardEvent.ctrlKey": None,
    "KeyboardEvent.shiftKey": None,
    "KeyboardEvent.altKey": None,
    "KeyboardEvent.metaKey": None,
    "InputEvent.data": None,
    "InputEvent.inputType": None,
    "InputEvent.isComposing": None,
    "EventTarget.addEventListener": "no signal option",
    "EventTarget.removeEventListener": "takes the handle addEventListener returned",
    "EventTarget.dispatchEvent": None,
    # Node
    "Node.nodeType": None,
    "Node.nodeName": None,
    "Node.textContent": None,
    "Node.parentNode": None,
    "Node.parentElement": None,
    "Node.ownerDocument": None,
    "Node.childNodes": "a snapshot (std::vector), not live",
    "Node.firstChild": None,
    "Node.lastChild": None,
    "Node.previousSibling": None,
    "Node.nextSibling": None,
    "Node.hasChildNodes": None,
    "Node.isConnected": None,
    "Node.contains": None,
    "Node.appendChild": None,
    "Node.insertBefore": None,
    "Node.removeChild": None,
    "Node.replaceChild": None,
    "Node.cloneNode": None,
    # ParentNode, ChildNode, NonDocumentTypeChildNode, NonElementParentNode
    **{f"{i}.{m}": None
       for i in ("Element", "Document", "DocumentFragment")
       for m in ("firstElementChild", "lastElementChild", "childElementCount",
                 "querySelector", "querySelectorAll", "append", "prepend",
                 "replaceChildren")},
    **{f"{i}.children": "a snapshot (std::vector), not live"
       for i in ("Element", "Document", "DocumentFragment")},
    **{f"{i}.{m}": None
       for i in ("Element", "CharacterData")
       for m in ("before", "after", "replaceWith", "remove",
                 "previousElementSibling", "nextElementSibling")},
    "Document.getElementById": None,
    "DocumentFragment.getElementById": None,
    # CharacterData / Text
    "CharacterData.data": None,
    "CharacterData.length": None,
    # Element
    "Element.tagName": None,
    "Element.id": None,
    "Element.className": None,
    "Element.classList": None,
    "Element.getAttribute": None,
    "Element.hasAttribute": None,
    "Element.getAttributeNames": None,
    "Element.setAttribute": None,
    "Element.removeAttribute": None,
    "Element.toggleAttribute": None,
    "Element.matches": None,
    "Element.closest": None,
    "Element.innerHTML": None,
    "Element.outerHTML": "read only",
    "HTMLElement.style": None,
    "SVGElement.style": None,
    "MathMLElement.style": None,
    "HTMLElement.dataset": None,
    "SVGElement.dataset": None,
    "MathMLElement.dataset": None,
    # DOMTokenList (classList)
    "DOMTokenList.length": None,
    "DOMTokenList.item": None,
    "DOMTokenList.contains": None,
    "DOMTokenList.add": None,
    "DOMTokenList.remove": None,
    "DOMTokenList.toggle": None,
    "DOMTokenList.replace": None,
    "DOMTokenList.value": None,
    # CSSStyleDeclaration (inline and computed style)
    "CSSStyleDeclaration.getPropertyValue": None,
    "CSSStyleDeclaration.setProperty": None,
    "CSSStyleDeclaration.removeProperty": None,
    # Document
    "Document.createElement": "no options argument",
    "Document.createTextNode": None,
    "Document.createDocumentFragment": None,
    "Document.documentElement": None,
    "Document.head": None,
    "Document.body": "read only",
    "Document.title": None,
    "Document.defaultView": None,
    "Document.activeElement": None,
    "Document.hasFocus": None,
    "Document.elementFromPoint": None,
    "Document.elementsFromPoint": None,
    # CSSStyleDeclaration, Tier 2
    "CSSStyleDeclaration.getPropertyPriority": None,
    "CSSStyleDeclaration.length": None,
    "CSSStyleDeclaration.item": None,
    "CSSStyleDeclaration.cssText": None,
    # Measuring and scrolling
    **{f"Element.{m}": None
       for m in ("getBoundingClientRect", "clientLeft", "clientTop",
                 "clientWidth", "clientHeight", "scrollWidth", "scrollHeight",
                 "scrollLeft", "scrollTop", "setPointerCapture",
                 "releasePointerCapture", "hasPointerCapture")},
    "Element.getClientRects": "a std::vector",
    "Element.scrollTo": "no promise",
    "Element.scrollBy": "no promise",
    "Element.scrollIntoView": "no promise; no container option",
    **{f"HTMLElement.{m}": None
       for m in ("offsetLeft", "offsetTop", "offsetWidth", "offsetHeight",
                 "offsetParent", "innerText", "click")},
    "HTMLElement.hidden": "true or false; not \"until-found\"",
    **{f"{i}.{m}": None
       for i in ("HTMLElement", "SVGElement", "MathMLElement")
       for m in ("focus", "blur", "tabIndex")},
    **{f"DOMRect.{m}": "read only" for m in ("x", "y", "width", "height")},
    "DOMRect.constructor": None,
    **{f"DOMRectReadOnly.{m}": None
       for m in ("x", "y", "width", "height", "left", "top", "right",
                 "bottom")},
    # Forms
    **{f"{i}.{m}": None
       for i in ("HTMLInputElement", "HTMLTextAreaElement", "HTMLButtonElement",
                 "HTMLSelectElement")
       for m in ("name", "disabled", "form", "willValidate", "checkValidity",
                 "reportValidity", "validationMessage", "setCustomValidity",
                 "type", "value")},
    **{f"{i}.{m}": None
       for i in ("HTMLInputElement", "HTMLTextAreaElement")
       for m in ("defaultValue", "placeholder", "readOnly", "required",
                 "select")},
    **{f"{i}.{m}": "read only; use setSelectionRange"
       for i in ("HTMLInputElement", "HTMLTextAreaElement")
       for m in ("selectionStart", "selectionEnd")},
    **{f"{i}.setSelectionRange": None
       for i in ("HTMLInputElement", "HTMLTextAreaElement")},
    **{f"{i}.setRangeText": "replaces the selection; no range arguments"
       for i in ("HTMLInputElement", "HTMLTextAreaElement")},
    **{f"HTMLInputElement.{m}": None
       for m in ("checked", "indeterminate", "valueAsNumber", "min", "max",
                 "step", "stepUp", "stepDown")},
    "HTMLTextAreaElement.textLength": None,
    **{f"HTMLSelectElement.{m}": None
       for m in ("selectedIndex", "multiple", "required")},
    "HTMLSelectElement.length": "read only",
    "HTMLSelectElement.options": "a snapshot (std::vector), not live",
    "HTMLSelectElement.selectedOptions": "a snapshot (std::vector), not live",
    **{f"HTMLOptionElement.{m}": None
       for m in ("value", "text", "index", "selected", "disabled")},
    "HTMLOptionElement.label": "read only",
    "HTMLFormElement.name": "read only",
    "HTMLFormElement.elements": "a snapshot (std::vector), not live",
    **{f"HTMLFormElement.{m}": None
       for m in ("length", "requestSubmit", "submit", "reset", "checkValidity",
                 "reportValidity")},
    # Window and MediaQueryList
    **{f"Window.{m}": None
       for m in ("window", "document", "innerWidth", "innerHeight",
                 "outerWidth", "outerHeight", "devicePixelRatio", "scrollX",
                 "scrollY", "getComputedStyle", "matchMedia", "setTimeout",
                 "setInterval", "clearTimeout", "clearInterval",
                 "requestAnimationFrame", "cancelAnimationFrame")},
    "Window.scrollTo": "no promise",
    "Window.scrollBy": "no promise",
    "MediaQueryList.matches": None,
    "MediaQueryList.media": None,
    # Observers
    **{f"MutationObserver.{m}": None
       for m in ("constructor", "observe", "disconnect", "takeRecords")},
    **{f"MutationRecord.{m}": None
       for m in ("type", "target", "addedNodes", "removedNodes",
                 "previousSibling", "nextSibling", "attributeName",
                 "oldValue")},
    **{f"ResizeObserver.{m}": None
       for m in ("constructor", "observe", "unobserve", "disconnect")},
    **{f"ResizeObserverEntry.{m}": None
       for m in ("target", "contentRect", "contentBoxSize", "borderBoxSize")},
    "ResizeObserverSize.inlineSize": None,
    "ResizeObserverSize.blockSize": None,
    "IntersectionObserver.constructor": "root, rootMargin and threshold options",
    **{f"IntersectionObserver.{m}": None
       for m in ("observe", "unobserve", "disconnect", "takeRecords")},
    **{f"IntersectionObserverEntry.{m}": None
       for m in ("target", "isIntersecting", "intersectionRatio",
                 "boundingClientRect", "intersectionRect", "rootBounds",
                 "time")},
    # Events, Tier 3
    "DragEvent.dataTransfer": None,
    "ClipboardEvent.clipboardData": None,
    "ToggleEvent.oldState": None,
    "ToggleEvent.newState": None,
    "AnimationEvent.animationName": None,
    "TransitionEvent.propertyName": None,
    **{f"{i}.{m}": None
       for i in ("AnimationEvent", "TransitionEvent")
       for m in ("elapsedTime", "pseudoElement")},
    # Components: templates, shadow trees, slots
    "HTMLTemplateElement.content": None,
    "Element.attachShadow":
        "no customElementRegistry and referenceTarget options",
    "Element.shadowRoot": None,
    "Element.slot": None,
    "Element.assignedSlot": None,
    **{f"ShadowRoot.{m}": None
       for m in ("mode", "host", "innerHTML", "delegatesFocus",
                 "slotAssignment", "firstElementChild", "lastElementChild",
                 "childElementCount", "querySelector", "querySelectorAll",
                 "append", "prepend", "replaceChildren", "getElementById",
                 "activeElement", "elementFromPoint", "elementsFromPoint")},
    "ShadowRoot.children": "a snapshot (std::vector), not live",
    **{f"HTMLSlotElement.{m}": None
       for m in ("name", "assignedNodes", "assignedElements", "assign")},
    # Dialogs and popovers
    "HTMLDialogElement.open": "read only",
    "HTMLDialogElement.requestClose": "no returnValue argument",
    **{f"HTMLDialogElement.{m}": None
       for m in ("returnValue", "closedBy", "show", "showModal", "close")},
    **{f"HTMLElement.{m}": None
       for m in ("popover", "showPopover", "hidePopover")},
    "HTMLElement.togglePopover": "no source option",
    # Style sheets
    **{f"{i}.{m}": "a snapshot (std::vector), not live"
       for i in ("Document", "ShadowRoot")
       for m in ("styleSheets", "adoptedStyleSheets")},
    "CSSStyleSheet.constructor": "takes the CSS text; no baseURL option",
    "CSSStyleSheet.cssRules": "a snapshot (std::vector), not live",
    **{f"CSSStyleSheet.{m}": None
       for m in ("insertRule", "deleteRule", "replaceSync")},
    "StyleSheet.ownerNode": None,
    "StyleSheet.disabled": None,
    "CSSRule.cssText": "read only",
    **{f"CSSRule.{m}": None for m in ("type", "parentRule", "parentStyleSheet")},
    **{f"{i}.cssRules": "a snapshot (std::vector), not live"
       for i in ("CSSGroupingRule", "CSSStyleRule")},
    "CSSStyleRule.selectorText": None,
    "CSSStyleRule.style": None,
    # Animations
    "Element.animate": "keyframes as a list; no timeline and range options",
    "Element.getAnimations": None,
    "Animation.currentTime": "in milliseconds; can't be set to null",
    **{f"Animation.{m}": None
       for m in ("playbackRate", "playState", "replaceState", "pending", "id",
                 "commitStyles", "finish", "play", "pause", "reverse",
                 "updatePlaybackRate", "persist", "cancel")},
    # Ranges and selection
    "Document.createRange": None,
    "Document.getSelection": None,
    "Window.getSelection": None,
    **{f"AbstractRange.{m}": "on Range"
       for m in ("startContainer", "endContainer", "startOffset", "endOffset",
                 "collapsed")},
    **{f"Range.{m}": None
       for m in ("commonAncestorContainer", "setStart", "setEnd",
                 "setStartBefore", "setStartAfter", "setEndBefore",
                 "setEndAfter", "collapse", "selectNode", "selectNodeContents",
                 "compareBoundaryPoints", "deleteContents", "extractContents",
                 "cloneContents", "insertNode", "surroundContents",
                 "cloneRange", "isPointInRange", "comparePoint",
                 "intersectsNode", "getBoundingClientRect",
                 "createContextualFragment")},
    "Range.getClientRects": "a std::vector",
    **{f"Selection.{m}": None
       for m in ("anchorNode", "anchorOffset", "focusNode", "focusOffset",
                 "isCollapsed", "rangeCount", "type", "direction",
                 "getRangeAt", "addRange", "removeRange", "removeAllRanges",
                 "collapse", "collapseToStart", "collapseToEnd", "extend",
                 "setBaseAndExtent", "selectAllChildren", "deleteFromDocument",
                 "containsNode", "modify")},
    # Drag and drop, clipboard (navigator.clipboard is outside this list)
    "Window.navigator": "clipboard().readText() and writeText() only",
    "DataTransfer.constructor": "DataTransfer::create()",
    "DataTransfer.types": "a std::vector",
    "DataTransfer.files": "a std::vector",
    **{f"DataTransfer.{m}": None
       for m in ("dropEffect", "effectAllowed", "setDragImage", "getData",
                 "setData", "clearData")},
}

IFACE_DESC = {
    "EventTarget": "Base of everything that can receive events.",
    "Node": "Base of every item in the document tree: elements, text, comments, the document.",
    "Element": "An element in the document, such as `<div>` or `<svg>`.",
    "Document": "The whole page: entry point for finding and creating nodes.",
    "DocumentFragment": "A lightweight container of nodes that isn't part of the page, used to build a subtree before inserting it.",
    "ShadowRoot": "The root of an element's shadow DOM tree (Web Components).",
    "Text": "A run of text inside an element.",
    "CharacterData": "Base of nodes that hold text: Text, Comment, ProcessingInstruction.",
    "Comment": "An HTML comment `<!-- -->`.",
    "Attr": "An attribute of an element, as a node.",
    "NamedNodeMap": "The collection of an element's attributes.",
    "NodeList": "A list of nodes, as returned by querySelectorAll and childNodes.",
    "HTMLCollection": "A live list of elements, as returned by children and getElementsByTagName.",
    "DOMTokenList": "A set of space-separated tokens, such as classList.",
    "DOMStringMap": "The dataset object: maps data-* attributes to properties.",
    "MutationObserver": "Calls back when the DOM tree changes.",
    "MutationRecord": "One change reported to a MutationObserver.",
    "TreeWalker": "Walks a subtree with a filter, forwards and backwards.",
    "NodeIterator": "Iterates over a subtree in document order with a filter.",
    "Range": "A span of the document between two boundary points.",
    "StaticRange": "A span of the document that doesn't update when the DOM changes.",
    "AbstractRange": "Base of Range and StaticRange.",
    "Event": "Base of all events: what happened, where, and how to stop it.",
    "CustomEvent": "An event created by the page, with a detail payload.",
    "AbortController": "Creates an AbortSignal and aborts it, e.g. to remove event listeners.",
    "AbortSignal": "Signals that an operation should stop.",
    "DOMImplementation": "Creates new documents and document types.",
    "DocumentType": "The `<!DOCTYPE>` node.",
    "CustomElementRegistry": "customElements: defines custom elements (Web Components).",
    "HTMLElement": "Base of all HTML elements.",
    "HTMLUnknownElement": "An element with a tag name HTML doesn't define.",
    "HTMLFormControlsCollection": "The elements of a form (form.elements).",
    "HTMLOptionsCollection": "The options of a `<select>`.",
    "HTMLAllCollection": "document.all (legacy).",
    "FormData": "The fields of a form as key/value pairs.",
    "ValidityState": "Why a form field is valid or invalid.",
    "CSSStyleDeclaration": "A set of CSS properties: an element's inline style, a rule's style, or a computed style.",
    "CSSStyleSheet": "A stylesheet: its rules, and adding or removing them.",
    "StyleSheet": "Base of stylesheets.",
    "StyleSheetList": "The stylesheets of a document (document.styleSheets).",
    "CSSRule": "Base of CSS rules.",
    "CSSRuleList": "A list of CSS rules.",
    "CSSStyleRule": "A style rule: selector plus declarations.",
    "MediaQueryList": "A media query and whether it matches (matchMedia).",
    "MediaList": "The media queries of a stylesheet or rule.",
    "CSS": "Namespace with CSS helpers: supports(), escape(), units.",
    "StylePropertyMap": "Typed OM: an element's styles as typed values.",
    "StylePropertyMapReadOnly": "Typed OM: read-only styles as typed values.",
    "CSSStyleValue": "Typed OM: base of typed CSS values.",
    "SVGElement": "Base of all SVG elements.",
    "SVGGraphicsElement": "Base of SVG elements that draw something.",
    "SVGGeometryElement": "Base of SVG shapes; path length and hit testing.",
    "DOMRect": "A rectangle: x, y, width, height.",
    "DOMRectReadOnly": "A read-only rectangle.",
    "DOMPoint": "A 2D or 3D point.",
    "DOMMatrix": "A 2D or 3D transformation matrix.",
    "DOMQuad": "Four points, e.g. a transformed rectangle.",
    "Selection": "The user's text selection (getSelection()).",
    "Animation": "A running animation: play, pause, cancel, timing.",
    "KeyframeEffect": "The keyframes and timing an animation applies to an element.",
    "DocumentTimeline": "The document's animation timeline.",
    "ResizeObserver": "Calls back when an element's size changes.",
    "IntersectionObserver": "Calls back when an element enters or leaves the viewport or another element.",
    "DOMParser": "Parses an HTML or XML string into a document.",
    "XMLSerializer": "Turns a node tree back into an XML/HTML string.",
    "XPathEvaluator": "Evaluates XPath expressions.",
    "MathMLElement": "Base of MathML elements (math formulas).",
    "Window": "The global object: the window, timers, styles, scrolling, selection.",
    "ViewTransition": "A view transition started by startViewTransition().",
}

# Plain-language descriptions. Key "Interface.member" or just "member".
DESC = {
    # EventTarget / events
    "addEventListener": "Calls a function each time an event of the given type reaches this object.",
    "removeEventListener": "Removes a listener added with addEventListener.",
    "dispatchEvent": "Fires an event at this object.",
    "Event.type": "The event's name, such as \"click\".",
    "Event.target": "The object the event was originally fired at.",
    "Event.currentTarget": "The object whose listener is running now.",
    "Event.preventDefault": "Cancels the browser's default action, e.g. following a link.",
    "Event.stopPropagation": "Stops the event from reaching more objects.",
    "Event.stopImmediatePropagation": "Stops the event, including other listeners on the same object.",
    "Event.composedPath": "The list of objects the event travels through.",
    "Event.bubbles": "Whether the event bubbles up through ancestors.",
    "Event.cancelable": "Whether preventDefault() has an effect.",
    "Event.defaultPrevented": "Whether preventDefault() was called.",
    "Event.eventPhase": "Capturing, at target, or bubbling.",
    "Event.timeStamp": "When the event was created.",
    "Event.isTrusted": "True for events from the browser, false for ones the page fired.",
    "CustomEvent.detail": "Data attached by whoever fired the event.",
    # Node
    "Node.nodeName": "The node's name: the tag name for elements, #text for text.",
    "Node.nodeType": "A number saying what kind of node this is.",
    "Node.nodeValue": "The text of text and comment nodes.",
    "Node.textContent": "All text inside the node; setting it replaces the children with text.",
    "Node.parentNode": "The parent node.",
    "Node.parentElement": "The parent, if it is an element.",
    "Node.childNodes": "All child nodes, including text.",
    "Node.firstChild": "The first child node.",
    "Node.lastChild": "The last child node.",
    "Node.nextSibling": "The next node with the same parent.",
    "Node.previousSibling": "The previous node with the same parent.",
    "Node.ownerDocument": "The document this node belongs to.",
    "Node.appendChild": "Adds a node as the last child.",
    "Node.insertBefore": "Inserts a node before a given child.",
    "Node.removeChild": "Removes a child node.",
    "Node.replaceChild": "Replaces a child node with another.",
    "Node.cloneNode": "Copies the node, optionally with its whole subtree.",
    "Node.contains": "Whether a node is this node or inside it.",
    "Node.hasChildNodes": "Whether the node has children.",
    "Node.isConnected": "Whether the node is in the document.",
    "Node.isEqualNode": "Whether two nodes have the same structure and content.",
    "Node.isSameNode": "Whether two references are the same node.",
    "Node.compareDocumentPosition": "Where a node is relative to this one in the document.",
    "Node.getRootNode": "The root of the tree: the document or a shadow root.",
    "Node.normalize": "Merges adjacent text nodes in the subtree.",
    "Node.baseURI": "The base URL used to resolve relative URLs.",
    # ParentNode / ChildNode / NonElementParentNode
    "querySelector": "The first element inside this one that matches a CSS selector.",
    "querySelectorAll": "All elements inside this one that match a CSS selector.",
    "getElementById": "The element with the given id.",
    "children": "The child elements (no text nodes).",
    "childElementCount": "The number of child elements.",
    "firstElementChild": "The first child element.",
    "lastElementChild": "The last child element.",
    "nextElementSibling": "The next element with the same parent.",
    "previousElementSibling": "The previous element with the same parent.",
    "append": "Adds nodes or text at the end.",
    "prepend": "Adds nodes or text at the start.",
    "replaceChildren": "Replaces all children with the given nodes or text.",
    "moveBefore": "Moves a node without removing it first, keeping its state.",
    "before": "Inserts nodes or text before this node.",
    "after": "Inserts nodes or text after this node.",
    "replaceWith": "Replaces this node with nodes or text.",
    "remove": "Removes this node from its parent.",
    "getElementsByTagName": "A live list of descendants with a tag name.",
    "getElementsByClassName": "A live list of descendants with all the given classes.",
    "getElementsByTagNameNS": "Like getElementsByTagName, with a namespace.",
    # Element
    "Element.tagName": "The tag name, upper-case for HTML elements.",
    "Element.localName": "The tag name without a namespace prefix.",
    "Element.id": "The element's id attribute.",
    "Element.className": "The class attribute as a string.",
    "Element.classList": "The classes, with add(), remove(), toggle(), contains().",
    "Element.attributes": "All attributes, as a collection.",
    "Element.getAttribute": "An attribute's value.",
    "Element.setAttribute": "Sets an attribute's value.",
    "Element.removeAttribute": "Removes an attribute.",
    "Element.hasAttribute": "Whether an attribute exists.",
    "Element.hasAttributes": "Whether the element has any attributes.",
    "Element.toggleAttribute": "Adds or removes a boolean attribute.",
    "Element.getAttributeNames": "The names of all attributes.",
    "Element.closest": "The nearest ancestor (or itself) that matches a CSS selector.",
    "Element.matches": "Whether the element matches a CSS selector.",
    "Element.innerHTML": "The element's content as HTML; setting it parses HTML.",
    "Element.outerHTML": "The element itself and its content as HTML.",
    "Element.insertAdjacentHTML": "Parses HTML and inserts it next to or inside the element.",
    "Element.insertAdjacentElement": "Inserts an element next to or inside this one.",
    "Element.insertAdjacentText": "Inserts text next to or inside this element.",
    "Element.setHTMLUnsafe": "Sets the content from HTML, including declarative shadow roots.",
    "Element.getHTML": "Serializes the content as HTML, optionally with shadow roots.",
    "Element.getBoundingClientRect": "The element's box relative to the viewport.",
    "Element.getClientRects": "The boxes of each line or fragment of the element.",
    "Element.scrollIntoView": "Scrolls so the element is visible.",
    "Element.scrollTo": "Scrolls the element's content to a position.",
    "Element.scrollBy": "Scrolls the element's content by an amount.",
    "Element.scroll": "Scrolls the element's content to a position.",
    "Element.scrollTop": "How far the content is scrolled vertically.",
    "Element.scrollLeft": "How far the content is scrolled horizontally.",
    "Element.scrollWidth": "The full width of the content, including the hidden part.",
    "Element.scrollHeight": "The full height of the content, including the hidden part.",
    "Element.clientWidth": "Inner width: content plus padding.",
    "Element.clientHeight": "Inner height: content plus padding.",
    "Element.clientTop": "Width of the top border.",
    "Element.clientLeft": "Width of the left border.",
    "Element.attachShadow": "Creates a shadow DOM tree for the element.",
    "Element.shadowRoot": "The element's open shadow root.",
    "Element.slot": "The name of the shadow DOM slot this element goes into.",
    "Element.assignedSlot": "The slot this element is shown in.",
    "Element.animate": "Starts a Web Animation on the element.",
    "Element.getAnimations": "The animations running on the element.",
    "Element.requestFullscreen": "Shows the element fullscreen.",
    "Element.setPointerCapture": "Sends a pointer's events to this element until released.",
    "Element.releasePointerCapture": "Stops pointer capture.",
    "Element.hasPointerCapture": "Whether this element has pointer capture.",
    "Element.computedStyleMap": "Typed OM: the computed styles as typed values.",
    "Element.checkVisibility": "Whether the element is rendered and visible.",
    "Element.part": "The element's shadow parts, for ::part() styling.",
    "Element.role": "The ARIA role.",
    # HTMLElement and the style/dataset mixins
    "style": "The element's inline style (the style attribute).",
    "dataset": "The data-* attributes as properties (data-user-id ↔ dataset.userId).",
    "focus": "Gives the element keyboard focus.",
    "blur": "Removes keyboard focus.",
    "tabIndex": "Order in keyboard (Tab) navigation.",
    "autofocus": "Focuses the element when the page loads.",
    "HTMLElement.hidden": "Hides the element (the hidden attribute).",
    "HTMLElement.innerText": "The rendered text; setting it replaces the content with text.",
    "HTMLElement.outerText": "Like innerText, but setting it replaces the element itself.",
    "HTMLElement.title": "Tooltip text.",
    "HTMLElement.lang": "The element's language.",
    "HTMLElement.dir": "Text direction: ltr, rtl or auto.",
    "HTMLElement.click": "Simulates a mouse click.",
    "HTMLElement.offsetWidth": "Layout width, including borders.",
    "HTMLElement.offsetHeight": "Layout height, including borders.",
    "HTMLElement.offsetTop": "Distance from the offsetParent's top.",
    "HTMLElement.offsetLeft": "Distance from the offsetParent's left.",
    "HTMLElement.offsetParent": "The nearest positioned ancestor.",
    "HTMLElement.contentEditable": "Whether the user can edit the content.",
    "HTMLElement.isContentEditable": "Whether the content is editable.",
    "HTMLElement.draggable": "Whether the element can be dragged.",
    "HTMLElement.popover": "Makes the element a popover.",
    "HTMLElement.showPopover": "Shows the popover.",
    "HTMLElement.hidePopover": "Hides the popover.",
    "HTMLElement.togglePopover": "Shows or hides the popover.",
    "HTMLElement.inert": "Makes the element and its content non-interactive.",
    "HTMLElement.attachInternals": "Gives a custom element access to form and ARIA features.",
    # Document
    "Document.createElement": "Creates an element with a tag name.",
    "Document.createElementNS": "Creates an element in a namespace, e.g. SVG.",
    "Document.createTextNode": "Creates a text node.",
    "Document.createComment": "Creates a comment node.",
    "Document.createDocumentFragment": "Creates an empty DocumentFragment.",
    "Document.createRange": "Creates a Range.",
    "Document.createTreeWalker": "Creates a TreeWalker over a subtree.",
    "Document.createNodeIterator": "Creates a NodeIterator over a subtree.",
    "Document.createEvent": "Creates an event (legacy; use constructors).",
    "Document.createAttribute": "Creates an Attr node.",
    "Document.importNode": "Copies a node from another document into this one.",
    "Document.adoptNode": "Moves a node from another document into this one.",
    "Document.body": "The `<body>` element.",
    "Document.head": "The `<head>` element.",
    "Document.documentElement": "The root element, `<html>`.",
    "Document.title": "The page title.",
    "Document.forms": "All `<form>` elements.",
    "Document.images": "All `<img>` elements.",
    "Document.links": "All links (`<a>` and `<area>` with href).",
    "Document.scripts": "All `<script>` elements.",
    "Document.activeElement": "The element that has focus.",
    "Document.getElementsByName": "Elements with a name attribute.",
    "Document.elementFromPoint": "The topmost element at a point in the viewport.",
    "Document.elementsFromPoint": "All elements at a point in the viewport.",
    "Document.caretPositionFromPoint": "The text position at a point in the viewport.",
    "Document.getSelection": "The user's text selection.",
    "Document.styleSheets": "The document's stylesheets.",
    "adoptedStyleSheets": "Stylesheets built in code and applied to the document or shadow root.",
    "activeElement": "The element that has focus.",
    "Document.readyState": "Loading, interactive or complete.",
    "Document.URL": "The document's URL.",
    "Document.hasFocus": "Whether the document has focus.",
    "Document.exitFullscreen": "Leaves fullscreen.",
    "fullscreenElement": "The element shown fullscreen.",
    "Document.startViewTransition": "Animates between two states of the page.",
    "Document.visibilityState": "Whether the page is visible.",
    "Document.hidden": "Whether the page is hidden.",
    "Document.cookie": "The document's cookies.",
    "Document.write": "Writes HTML into the document while it loads (legacy).",
    "Document.designMode": "Makes the whole document editable.",
    "Document.execCommand": "Runs an editing command (legacy).",
    # Collections
    "length": "Number of items.",
    "item": "The item at an index.",
    "namedItem": "The item with a name or id.",
    "DOMTokenList.add": "Adds tokens.",
    "DOMTokenList.remove": "Removes tokens.",
    "DOMTokenList.toggle": "Adds a token if missing, removes it if present.",
    "DOMTokenList.contains": "Whether a token is present.",
    "DOMTokenList.replace": "Replaces one token with another.",
    "DOMTokenList.value": "All tokens as one string.",
    # Observers
    "observe": "Starts watching.",
    "unobserve": "Stops watching one target.",
    "disconnect": "Stops watching everything.",
    "takeRecords": "Returns and clears the pending records.",
    # CSSStyleDeclaration
    "CSSStyleDeclaration.getPropertyValue": "The value of a CSS property.",
    "CSSStyleDeclaration.setProperty": "Sets a CSS property, optionally !important.",
    "CSSStyleDeclaration.removeProperty": "Removes a CSS property.",
    "CSSStyleDeclaration.getPropertyPriority": "\"important\" if the property is !important.",
    "CSSStyleDeclaration.cssText": "All declarations as text.",
    "CSSStyleSheet.insertRule": "Adds a rule.",
    "CSSStyleSheet.deleteRule": "Removes a rule.",
    "CSSStyleSheet.replace": "Replaces all rules from text, asynchronously.",
    "CSSStyleSheet.replaceSync": "Replaces all rules from text.",
    "CSSStyleSheet.cssRules": "The sheet's rules.",
    "CSS.supports": "Whether the browser supports a CSS property and value, or a condition.",
    "CSS.escape": "Escapes a string for use in a CSS selector.",
    # Window
    "Window.getComputedStyle": "The styles actually applied to an element.",
    "Window.matchMedia": "Tests a media query and lets you listen for changes.",
    "Window.requestAnimationFrame": "Calls a function before the next repaint.",
    "Window.cancelAnimationFrame": "Cancels a requestAnimationFrame callback.",
    "Window.requestIdleCallback": "Calls a function when the main thread is idle.",
    "setTimeout": "Calls a function after a delay.",
    "setInterval": "Calls a function repeatedly.",
    "clearTimeout": "Cancels a setTimeout.",
    "clearInterval": "Cancels a setInterval.",
    "queueMicrotask": "Runs a function as soon as the current task finishes.",
    "structuredClone": "Deep-copies a value.",
    "Window.getSelection": "The user's text selection.",
    "Window.scrollTo": "Scrolls the page to a position.",
    "Window.scrollBy": "Scrolls the page by an amount.",
    "Window.scroll": "Scrolls the page to a position.",
    "Window.scrollX": "How far the page is scrolled horizontally.",
    "Window.scrollY": "How far the page is scrolled vertically.",
    "Window.innerWidth": "Viewport width.",
    "Window.innerHeight": "Viewport height.",
    "Window.devicePixelRatio": "Physical pixels per CSS pixel.",
    "Window.customElements": "The registry for defining custom elements.",
    "Window.document": "The window's document.",
    "Window.alert": "Shows a message box.",
    "Window.confirm": "Shows an OK/Cancel box.",
    "Window.prompt": "Shows a box asking for text.",
    # Forms
    "HTMLFormElement.submit": "Submits the form without validation or submit event.",
    "HTMLFormElement.requestSubmit": "Submits the form like a submit button would.",
    "HTMLFormElement.reset": "Resets all fields.",
    "HTMLFormElement.elements": "The form's controls.",
    "checkValidity": "Whether the value is valid; fires invalid if not.",
    "reportValidity": "Like checkValidity, and shows the problem to the user.",
    "setCustomValidity": "Sets a custom error message (empty = valid).",
    "validity": "Why the value is valid or invalid.",
    "validationMessage": "The message the browser would show.",
    "willValidate": "Whether the control takes part in validation.",
    "HTMLInputElement.value": "The current value.",
    "HTMLInputElement.checked": "Whether a checkbox or radio is checked.",
    "HTMLInputElement.select": "Selects all text in the field.",
    "HTMLInputElement.setSelectionRange": "Selects part of the text.",
    "HTMLInputElement.valueAsNumber": "The value as a number.",
    "HTMLInputElement.valueAsDate": "The value as a date.",
    "HTMLInputElement.files": "Files chosen in a file input.",
    "HTMLInputElement.showPicker": "Opens the browser's picker, e.g. a date picker.",
    "HTMLTextAreaElement.value": "The current text.",
    "HTMLSelectElement.value": "The value of the selected option.",
    "HTMLSelectElement.selectedIndex": "Index of the selected option.",
    "HTMLSelectElement.options": "The options.",
    "HTMLTemplateElement.content": "The template's contents, as a DocumentFragment.",
    "HTMLDialogElement.showModal": "Shows the dialog as modal.",
    "HTMLDialogElement.show": "Shows the dialog.",
    "HTMLDialogElement.close": "Closes the dialog.",
    "HTMLDialogElement.open": "Whether the dialog is shown.",
    "HTMLCanvasElement.getContext": "Gets a drawing context (2d, webgl...).",
    "HTMLCanvasElement.toDataURL": "The picture as a data URL.",
    "HTMLMediaElement.play": "Starts playback.",
    "HTMLMediaElement.pause": "Pauses playback.",
    "HTMLMediaElement.currentTime": "The playback position in seconds.",
    "HTMLAnchorElement.href": "The link's URL.",
    "HTMLImageElement.src": "The image URL.",
    "HTMLImageElement.decode": "Waits until the image is decoded and ready.",
    "HTMLSlotElement.assignedNodes": "Nodes shown in this slot.",
    "HTMLSlotElement.assignedElements": "Elements shown in this slot.",
    # Ranges / selection
    "Range.setStart": "Sets the start of the range.",
    "Range.setEnd": "Sets the end of the range.",
    "Range.selectNode": "Makes the range cover a node.",
    "Range.selectNodeContents": "Makes the range cover a node's content.",
    "Range.deleteContents": "Removes the range's content.",
    "Range.extractContents": "Moves the range's content into a DocumentFragment.",
    "Range.cloneContents": "Copies the range's content into a DocumentFragment.",
    "Range.insertNode": "Inserts a node at the start of the range.",
    "Range.surroundContents": "Wraps the range's content in a node.",
    "Range.getBoundingClientRect": "The box around the range's content.",
    "Range.createContextualFragment": "Parses HTML in the context of the range.",
    "Selection.getRangeAt": "One range of the selection.",
    "Selection.addRange": "Adds a range to the selection.",
    "Selection.removeAllRanges": "Clears the selection.",
    "Selection.toString": "The selected text.",
    "Selection.collapse": "Puts the caret at a position.",
    # Custom elements
    "CustomElementRegistry.define": "Registers a custom element class for a tag name.",
    "CustomElementRegistry.get": "The class registered for a tag name.",
    "CustomElementRegistry.whenDefined": "Waits until a tag name is defined.",
    "CustomElementRegistry.upgrade": "Upgrades custom elements in a subtree.",
    # Animation
    "Animation.play": "Starts or resumes the animation.",
    "Animation.pause": "Pauses the animation.",
    "Animation.cancel": "Stops the animation and removes its effects.",
    "Animation.finish": "Jumps to the end.",
    "Animation.reverse": "Plays backwards.",
    "Animation.finished": "A promise that resolves when it finishes.",
    "Animation.currentTime": "The animation's position in time.",
    "Animation.playbackRate": "The playback speed.",
    "animate": "Starts a Web Animation on the element.",
    "getAnimations": "The animations running on the element.",
    # Parsing
    "DOMParser.parseFromString": "Parses HTML or XML text into a new document.",
    "XMLSerializer.serializeToString": "Turns a node tree into a string.",
    # Geometry
    "DOMMatrix.multiply": "Multiplies two matrices.",
    "DOMMatrix.translate": "Returns a translated matrix.",
    "DOMMatrix.scale": "Returns a scaled matrix.",
    "DOMMatrix.rotate": "Returns a rotated matrix.",
    "DOMMatrix.inverse": "Returns the inverted matrix.",
    # SVG
    "SVGGraphicsElement.getBBox": "The bounding box of the shape, in its own units.",
    "SVGGraphicsElement.getCTM": "The transformation to the nearest viewport.",
    "SVGGraphicsElement.getScreenCTM": "The transformation to the screen.",
    "SVGGeometryElement.getTotalLength": "The length of the path.",
    "SVGGeometryElement.getPointAtLength": "The point at a distance along the path.",
    "SVGGeometryElement.isPointInFill": "Whether a point is inside the shape.",
    "SVGGeometryElement.isPointInStroke": "Whether a point is on the outline.",
    "SVGSVGElement.viewBox": "The viewBox attribute.",
    "SVGSVGElement.createSVGPoint": "Creates an SVG point (legacy; use DOMPoint).",
}

# For a member shared through a mixin, which including interface's MDN page to link.
ROW_PRIORITY_LINK = ["Element", "Document", "HTMLElement", "Window", "DocumentFragment",
                     "SVGElement", "CharacterData", "Text", "DocumentType"]


def where(x):
    """Blink folder that defines x, e.g. 'core/dom'."""
    p = x.debug_info.all_locations[0].filepath.replace("\\", "/")
    parts = p.split("/")
    i = parts.index("renderer")
    return "/".join(parts[i + 1:i + 3])


def esc(s):
    return s.replace("|", "\\|")


def type_str(t):
    return t.syntactic_form.replace("<", "&lt;").replace(">", "&gt;")


def load_features():
    path = os.path.join(SRC, "third_party/blink/renderer/platform/runtime_enabled_features.json5")
    with open(path, encoding="utf-8") as f:
        data = json5.load(f)
    return {d["name"]: d.get("status", "") for d in data["data"]}


def flag_note(construct, features):
    """Notes for runtime flags that are not on by default."""
    notes = []
    for n in (str(f) for f in construct.exposure.runtime_enabled_features):
        st = features.get(n, "")
        if st != "stable":
            notes.append(f"behind flag `{n}`" + (f" ({st})" if isinstance(st, str) and st else ""))
    return notes


def exposed_on_window(iface):
    names = [g.global_name for g in iface.exposure.global_names_and_features]
    return "Window" in names or "*" in names


def tag_map():
    """Interface name -> HTML/SVG tag names that use it."""
    m = collections.defaultdict(list)
    for fname, ns in [("core/html/html_tag_names.json5", "HTML"),
                      ("core/svg/svg_tag_names.json5", "SVG")]:
        with open(os.path.join(SRC, "third_party/blink/renderer", fname), encoding="utf-8") as f:
            data = json5.load(f)
        for d in data["data"]:
            name = d["name"] if isinstance(d, dict) else d
            iface = d.get("interfaceName") if isinstance(d, dict) else None
            if not iface:
                iface = ns + name[0].upper() + name[1:] + "Element"
            m[iface].append(name)
    return m


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--out", default=os.path.join(KENO, "FEATURE_CHECKLIST.md"))
    ap.add_argument("--pickle", default=os.path.join(
        SRC, "out/Default/gen/third_party/blink/renderer/bindings/web_idl_database.pickle"))
    args = ap.parse_args()

    db = web_idl.Database.read_from_file(args.pickle)
    features = load_features()
    tags = tag_map()

    dir_to_section = {d: title for title, dirs in SECTIONS for d in dirs}
    by_section = collections.defaultdict(list)
    for iface in db.interfaces:
        if iface.is_mixin or not exposed_on_window(iface):
            continue
        if iface.identifier == "Window":
            by_section["Window"].append(iface)
            continue
        sec = dir_to_section.get(where(iface))
        if sec:
            by_section[sec].append(iface)
    for ns in db.namespaces:
        if ns.identifier == "CSS" and exposed_on_window(ns):
            by_section["CSS object model"].append(ns)

    # Mixin members are listed once, under the first interface that has them,
    # with the list of all interfaces that include the mixin.
    mixin_users = collections.defaultdict(list)
    for iface in (i for s in by_section.values() for i in s):
        for m in list(iface.attributes) + list(iface.operations):
            mx = getattr(m, "owner_mixin", None)
            if mx and iface.identifier not in mixin_users[mx.identifier]:
                mixin_users[mx.identifier].append(iface.identifier)

    seen_mixin_members = set()

    def status(keys):
        sup = [(k, SUPPORTED[k]) for k in keys if k in SUPPORTED]
        if not sup:
            return "⬜ Not yet", 0
        notes = sorted({n for _, n in sup if n})
        if len(sup) < len(keys):
            on = ", ".join(k.split(".")[0] for k, _ in sup)
            return f"🟡 Partial: only on {on}" + (f"; {'; '.join(notes)}" if notes else ""), 0.5
        if notes:
            return f"🟡 Partial: {'; '.join(notes)}", 0.5
        return "✅ Supported", 1

    def describe(iface_name, name):
        return DESC.get(f"{iface_name}.{name}") or DESC.get(name) or ""

    def args_str(op):
        return ", ".join(type_str(a.idl_type) + " " + a.identifier for a in op.arguments)

    def members_rows(iface):
        rows = []
        ifn = iface.identifier
        groups = collections.OrderedDict()
        for c in getattr(iface, "constructors", []):
            groups.setdefault(("ctor", ifn), []).append(c)
        for a in iface.attributes:
            groups.setdefault(("attr", a.identifier), []).append(a)
        for o in iface.operations:
            if o.identifier:
                groups.setdefault(("op", o.identifier), []).append(o)

        for (kind, name), items in groups.items():
            first = items[0]
            if where(first).startswith(EXCLUDED_MEMBER_DIRS):
                continue
            mixin = getattr(first, "owner_mixin", None)
            if mixin:
                key = (mixin.identifier, kind, name)
                if key in seen_mixin_members:
                    continue
                seen_mixin_members.add(key)
                users = mixin_users[mixin.identifier]
                link_iface = next((p for p in ROW_PRIORITY_LINK if p in users), users[0])
                keys = [f"{u}.{name}" for u in users]
                where_note = f" On {', '.join(users)} (from `{mixin.identifier}`)."
            else:
                link_iface = ifn
                keys = [f"{ifn}.{name}"]
                where_note = ""
            static = getattr(first, "is_static", False)
            if kind == "ctor":
                label = f"`new {ifn}()`"
                sigs = "; ".join(dict.fromkeys(f"`new {ifn}({args_str(c)})`" for c in items))
                desc = f"Creates a {ifn}. {sigs}"
                url = MDN + f"{ifn}/{ifn}"
                keys = [f"{ifn}.constructor"]
            elif kind == "attr":
                t = first.idl_type
                label = f"`{name}`" if mixin else f"`{ifn}.{name}`"
                if "EventHandler" in t.syntactic_form:
                    ev = name[2:] if name.startswith("on") else name
                    desc = f"Event handler property for the `{ev}` event."
                    url = MDN + f"{link_iface}/{ev}_event"
                else:
                    base = describe(link_iface if mixin else ifn, name)
                    tail = f"`{type_str(t)}`" + (", read-only." if first.is_readonly else ".")
                    desc = (base + " " + tail) if base else (
                        ("Read-only property" if first.is_readonly else "Property") + f" of type `{type_str(t)}`.")
                    url = MDN + f"{link_iface}/{name}" + ("_static" if static else "")
            else:
                label = f"`{name}()`" if mixin else f"`{ifn}.{name}()`"
                sigs = list(dict.fromkeys(
                    f"`{name}({args_str(o)}) → {type_str(o.return_type)}`" for o in items))
                base = describe(link_iface if mixin else ifn, name)
                desc = (base + " " if base else "") + "; ".join(sigs[:3]) + (" …" if len(sigs) > 3 else "")
                url = MDN + f"{link_iface}/{name}" + ("_static" if static else "")
            if static:
                desc = "Static. " + desc
            notes = flag_note(first, features)
            if notes:
                desc += " _(" + "; ".join(notes) + ")_"
            desc += where_note
            st, score = status(keys)
            rows.append((label, desc, url, st, score))

        consts = list(getattr(iface, "constants", []))
        if consts:
            names = [c.identifier for c in consts]
            shown = ", ".join(f"`{n}`" for n in names[:8]) + (f" and {len(names) - 8} more" if len(names) > 8 else "")
            rows.append((f"`{ifn}` constants", f"Numeric constants: {shown}.", MDN + ifn + "#constants", "⬜ Not yet", 0))
        if getattr(iface, "iterable", None) or getattr(iface, "maplike", None) or getattr(iface, "setlike", None):
            rows.append((f"`for (x of {ifn})`", "Iteration over the items (for…of, forEach, keys, values, entries).",
                         MDN + ifn, "⬜ Not yet", 0))
        return rows

    def iface_sort_key(i):
        n = i.identifier
        return (FIRST.index(n) if n in FIRST else len(FIRST), n.lower())

    totals = collections.Counter()
    out_sections = []
    for title, _ in SECTIONS:
        ifaces = sorted(by_section.get(title, []), key=iface_sort_key)
        if not ifaces:
            continue
        lines = [f"## {title}", "",
                 "| Feature | Description | MDN | Status |",
                 "|---|---|---|---|"]
        sec_rows = 0
        for iface in ifaces:
            ifn = iface.identifier
            rows = members_rows(iface)
            d = IFACE_DESC.get(ifn)
            if not d and ifn in tags:
                t = tags[ifn]
                d = "The " + ", ".join(f"`<{x}>`" for x in t[:6]) + (" …" if len(t) > 6 else "") + (
                    " element." if len(t) == 1 else " elements.")
            d = d or "Interface."
            inh = getattr(iface, "inherited", None)
            if inh:
                d += f" Inherits from {inh.identifier}."
            notes = flag_note(iface, features)
            if notes:
                d += " _(" + "; ".join(notes) + ")_"
            supported = sum(1 for r in rows if r[4] == 1)
            partial = sum(1 for r in rows if r[4] == 0.5)
            st = f"{supported}/{len(rows)} supported" + (f", {partial} partial" if partial else "")
            lines.append(f"| **{ifn}** | {esc(d)} | [MDN]({MDN}{ifn}) | {st} |")
            for label, desc, url, s, score in rows:
                lines.append(f"| {esc(label)} | {esc(desc)} | [MDN]({url}) | {esc(s)} |")
                totals["rows"] += 1
                totals["supported"] += score == 1
                totals["partial"] += score == 0.5
                sec_rows += 1
            totals["interfaces"] += 1
        out_sections.append((title, sec_rows, len(ifaces), lines))

    hdr = [
        "# kenochrome feature checklist",
        "",
        "Every DOM feature that JavaScript can use in a page, and whether kenochrome's",
        "C++ API (`api/KenoApi.h`) supports it yet.",
        "",
        "Generated by `tools/gen_feature_checklist.py` from Blink's WebIDL database",
        "(the same data Chromium uses to generate its JavaScript bindings), so it",
        "matches the engine version kenochrome builds. Do not edit by hand: change",
        "`SUPPORTED` in the script and run it again.",
        "",
        "- **Scope:** interfaces exposed to pages (`Window`) from Blink's DOM, events,",
        "  HTML, CSS, SVG, MathML, geometry, editing, animation, layout observers,",
        "  fullscreen, view transitions and parsing, plus `Window` itself. Not",
        "  included: APIs from Blink's `modules/` (canvas 2D, WebGL, audio, storage,",
        "  networking and so on), also when they add members to these interfaces,",
        "  and features only for workers.",
        "- **Mixins:** a member shared by several interfaces (for example",
        "  `querySelector` from `ParentNode`) is listed once, with the interfaces",
        "  that have it.",
        "- **MDN links** follow MDN's URL pattern. Chromium-only or very new",
        "  features may not have an MDN page yet.",
        "- **Flags:** features marked \"behind flag\" are experimental in this Chromium",
        "  version and off by default.",
        "",
        f"**Totals:** {totals['interfaces']} interfaces, {totals['rows']} features: "
        f"{totals['supported']} supported, {totals['partial']} partial.",
        "",
        "| Section | Interfaces | Features |",
        "|---|---|---|",
    ]
    for title, n, ni, _ in out_sections:
        anchor = title.lower().replace(",", "").replace(" ", "-")
        hdr.append(f"| [{title}](#{anchor}) | {ni} | {n} |")
    hdr.append("")
    body = []
    for *_, lines in out_sections:
        body += lines + [""]
    with open(args.out, "w", encoding="utf-8", newline="\n") as f:
        f.write("\n".join(hdr + body))
    print(f"wrote {args.out}: {totals['interfaces']} interfaces, {totals['rows']} features, "
          f"{totals['supported']} supported, {totals['partial']} partial")


if __name__ == "__main__":
    main()
