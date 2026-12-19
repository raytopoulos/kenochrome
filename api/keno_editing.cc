// Copyright 2026 George Raftopoulos
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

// Implementation of KenoApi.h's ranges, selection, drag and drop, clipboard,
// and the events that go with them and with animations and popovers.

#include <utility>

#include "kenochrome/api/keno_page.h"
#include "third_party/blink/renderer/bindings/core/v8/v8_union_string_trustedhtml.h"
#include "third_party/blink/renderer/core/clipboard/data_transfer.h"
#include "third_party/blink/renderer/core/clipboard/system_clipboard.h"
#include "third_party/blink/renderer/core/dom/document.h"
#include "third_party/blink/renderer/core/dom/document_fragment.h"
#include "third_party/blink/renderer/core/dom/range.h"
#include "third_party/blink/renderer/core/editing/dom_selection.h"
#include "third_party/blink/renderer/core/event_interface_names.h"
#include "third_party/blink/renderer/core/events/animation_event.h"
#include "third_party/blink/renderer/core/events/clipboard_event.h"
#include "third_party/blink/renderer/core/events/drag_event.h"
#include "third_party/blink/renderer/core/events/toggle_event.h"
#include "third_party/blink/renderer/core/events/transition_event.h"
#include "third_party/blink/renderer/core/fileapi/file.h"
#include "third_party/blink/renderer/core/fileapi/file_list.h"
#include "third_party/blink/renderer/core/frame/local_frame.h"
#include "third_party/blink/renderer/core/geometry/dom_rect.h"
#include "third_party/blink/renderer/core/geometry/dom_rect_list.h"

namespace keno {

namespace internal {

// Blink's DLL doesn't export the getters of some event classes, so read the
// members behind them. They are private, but C++ doesn't check access in an
// explicit template instantiation, which is what KENO_MEMBER uses. If Blink
// renames a member, this stops compiling.
template <typename Tag, typename Tag::Type kMember>
struct Reveal {
  friend typename Tag::Type MemberOf(Tag) { return kMember; }
};

#define KENO_MEMBER(tag, type, cls, member)  \
  struct tag {                               \
    using Type = type blink::cls::*;         \
    friend Type MemberOf(tag);               \
  };                                         \
  template struct Reveal<tag, &blink::cls::member>

KENO_MEMBER(ToggleOldState, blink::String, ToggleEvent, old_state_);
KENO_MEMBER(ToggleNewState, blink::String, ToggleEvent, new_state_);
KENO_MEMBER(AnimationName, blink::String, AnimationEvent, animation_name_);
KENO_MEMBER(AnimationTime,
            blink::AnimationTimeDelta,
            AnimationEvent,
            elapsed_time_);
KENO_MEMBER(AnimationPseudo, blink::String, AnimationEvent, pseudo_element_);
KENO_MEMBER(TransitionName, blink::String, TransitionEvent, property_name_);
KENO_MEMBER(TransitionTime,
            blink::AnimationTimeDelta,
            TransitionEvent,
            elapsed_time_);
KENO_MEMBER(TransitionPseudo, blink::String, TransitionEvent, pseudo_element_);
#undef KENO_MEMBER

}  // namespace internal

using internal::Access;
using internal::GetAs;
using internal::GetNode;
using internal::ToAtomic;
using internal::ToBlink;
using internal::ToStd;

// Events ------------------------------------------------------------------------

namespace {

template <typename T>
T* GetEvent(const Event& handle, const blink::AtomicString& interface_name) {
  blink::Event* e = Access::Get(handle);
  return e && e->InterfaceName() == interface_name ? static_cast<T*>(e)
                                                   : nullptr;
}

blink::DragEvent* GetDrag(const Event& handle) {
  blink::Event* e = Access::Get(handle);
  return e && e->IsDragEvent() ? static_cast<blink::DragEvent*>(e) : nullptr;
}

blink::ClipboardEvent* GetClipboard(const Event& handle) {
  return GetEvent<blink::ClipboardEvent>(
      handle, blink::event_interface_names::kClipboardEvent);
}

blink::ToggleEvent* GetToggle(const Event& handle) {
  return GetEvent<blink::ToggleEvent>(
      handle, blink::event_interface_names::kToggleEvent);
}

blink::AnimationEvent* GetAnimationEvent(const Event& handle) {
  return GetEvent<blink::AnimationEvent>(
      handle, blink::event_interface_names::kAnimationEvent);
}

blink::TransitionEvent* GetTransition(const Event& handle) {
  return GetEvent<blink::TransitionEvent>(
      handle, blink::event_interface_names::kTransitionEvent);
}

}  // namespace

template <>
DragEvent Event::as<DragEvent>() const {
  return Access::WrapEvent<DragEvent>(GetDrag(*this));
}

template <>
ClipboardEvent Event::as<ClipboardEvent>() const {
  return Access::WrapEvent<ClipboardEvent>(GetClipboard(*this));
}

template <>
ToggleEvent Event::as<ToggleEvent>() const {
  return Access::WrapEvent<ToggleEvent>(GetToggle(*this));
}

template <>
AnimationEvent Event::as<AnimationEvent>() const {
  return Access::WrapEvent<AnimationEvent>(GetAnimationEvent(*this));
}

template <>
TransitionEvent Event::as<TransitionEvent>() const {
  return Access::WrapEvent<TransitionEvent>(GetTransition(*this));
}

DataTransfer DragEvent::dataTransfer() const {
  blink::DragEvent* e = GetDrag(*this);
  return Access::WrapObject<DataTransfer>(e ? e->dataTransfer() : nullptr);
}

DataTransfer ClipboardEvent::clipboardData() const {
  blink::ClipboardEvent* e = GetClipboard(*this);
  return Access::WrapObject<DataTransfer>(e ? e->clipboardData() : nullptr);
}

std::string ToggleEvent::oldState() const {
  blink::ToggleEvent* e = GetToggle(*this);
  return e ? ToStd(e->*MemberOf(internal::ToggleOldState())) : std::string();
}

std::string ToggleEvent::newState() const {
  blink::ToggleEvent* e = GetToggle(*this);
  return e ? ToStd(e->*MemberOf(internal::ToggleNewState())) : std::string();
}

std::string AnimationEvent::animationName() const {
  blink::AnimationEvent* e = GetAnimationEvent(*this);
  return e ? ToStd(e->*MemberOf(internal::AnimationName())) : std::string();
}

double AnimationEvent::elapsedTime() const {
  blink::AnimationEvent* e = GetAnimationEvent(*this);
  return e ? (e->*MemberOf(internal::AnimationTime())).InSecondsF() : 0;
}

std::string AnimationEvent::pseudoElement() const {
  blink::AnimationEvent* e = GetAnimationEvent(*this);
  return e ? ToStd(e->*MemberOf(internal::AnimationPseudo())) : std::string();
}

std::string TransitionEvent::propertyName() const {
  blink::TransitionEvent* e = GetTransition(*this);
  return e ? ToStd(e->*MemberOf(internal::TransitionName())) : std::string();
}

double TransitionEvent::elapsedTime() const {
  blink::TransitionEvent* e = GetTransition(*this);
  return e ? (e->*MemberOf(internal::TransitionTime())).InSecondsF() : 0;
}

std::string TransitionEvent::pseudoElement() const {
  blink::TransitionEvent* e = GetTransition(*this);
  return e ? ToStd(e->*MemberOf(internal::TransitionPseudo())) : std::string();
}

// Range -------------------------------------------------------------------------

namespace {

blink::Range* GetRange(const Range& handle) {
  return Access::GetObject<blink::Range>(handle);
}

// Calls a method with a node, maybe more arguments, and an ExceptionState.
template <typename Method, typename... Args>
bool TryWithNode(const Range& handle,
                 Method method,
                 const Node& node,
                 Args... args) {
  blink::Range* r = GetRange(handle);
  blink::Node* n = GetNode(node);
  if (!r || !n) {
    return false;
  }
  blink::DummyExceptionStateForTesting exception_state;
  (r->*method)(n, args..., exception_state);
  return !exception_state.HadException();
}

std::vector<DOMRect> ToRects(blink::DOMRectList* list) {
  std::vector<DOMRect> result;
  for (unsigned i = 0; list && i < list->length(); ++i) {
    result.push_back(internal::ToRect(*list->item(i)));
  }
  return result;
}

}  // namespace

Range Document::createRange() const {
  auto* d = GetAs<blink::Document>(*this);
  return Access::WrapObject<Range>(d ? d->createRange() : nullptr);
}

Node Range::startContainer() const {
  blink::Range* r = GetRange(*this);
  return Access::Wrap<Node>(r ? r->startContainer() : nullptr);
}

unsigned Range::startOffset() const {
  blink::Range* r = GetRange(*this);
  return r ? r->startOffset() : 0;
}

Node Range::endContainer() const {
  blink::Range* r = GetRange(*this);
  return Access::Wrap<Node>(r ? r->endContainer() : nullptr);
}

unsigned Range::endOffset() const {
  blink::Range* r = GetRange(*this);
  return r ? r->endOffset() : 0;
}

bool Range::collapsed() const {
  blink::Range* r = GetRange(*this);
  return !r || r->collapsed();
}

Node Range::commonAncestorContainer() const {
  blink::Range* r = GetRange(*this);
  return Access::Wrap<Node>(r ? r->commonAncestorContainer() : nullptr);
}

bool Range::setStart(const Node& node, unsigned offset) const {
  using Method = void (blink::Range::*)(blink::Node*, unsigned,
                                        blink::ExceptionState&);
  return TryWithNode(*this, static_cast<Method>(&blink::Range::setStart), node,
                     offset);
}

bool Range::setEnd(const Node& node, unsigned offset) const {
  using Method = void (blink::Range::*)(blink::Node*, unsigned,
                                        blink::ExceptionState&);
  return TryWithNode(*this, static_cast<Method>(&blink::Range::setEnd), node,
                     offset);
}

bool Range::setStartBefore(const Node& node) const {
  return TryWithNode(*this, &blink::Range::setStartBefore, node);
}

bool Range::setStartAfter(const Node& node) const {
  return TryWithNode(*this, &blink::Range::setStartAfter, node);
}

bool Range::setEndBefore(const Node& node) const {
  return TryWithNode(*this, &blink::Range::setEndBefore, node);
}

bool Range::setEndAfter(const Node& node) const {
  return TryWithNode(*this, &blink::Range::setEndAfter, node);
}

void Range::collapse(bool toStart) const {
  if (blink::Range* r = GetRange(*this)) {
    r->collapse(toStart);
  }
}

bool Range::selectNode(const Node& node) const {
  return TryWithNode(*this, &blink::Range::selectNode, node);
}

bool Range::selectNodeContents(const Node& node) const {
  using Method = void (blink::Range::*)(blink::Node*, blink::ExceptionState&);
  return TryWithNode(
      *this, static_cast<Method>(&blink::Range::selectNodeContents), node);
}

std::optional<int> Range::compareBoundaryPoints(int how,
                                                const Range& other) const {
  blink::Range* r = GetRange(*this);
  blink::Range* o = GetRange(other);
  if (!r || !o || how < 0) {
    return std::nullopt;
  }
  blink::DummyExceptionStateForTesting exception_state;
  int result = r->compareBoundaryPoints(static_cast<unsigned>(how), o,
                                        exception_state);
  return exception_state.HadException() ? std::nullopt : std::optional(result);
}

std::optional<int> Range::comparePoint(const Node& node,
                                       unsigned offset) const {
  blink::Range* r = GetRange(*this);
  blink::Node* n = GetNode(node);
  if (!r || !n) {
    return std::nullopt;
  }
  blink::DummyExceptionStateForTesting exception_state;
  int result = r->comparePoint(n, offset, exception_state);
  return exception_state.HadException() ? std::nullopt : std::optional(result);
}

bool Range::isPointInRange(const Node& node, unsigned offset) const {
  blink::Range* r = GetRange(*this);
  blink::Node* n = GetNode(node);
  if (!r || !n) {
    return false;
  }
  blink::DummyExceptionStateForTesting exception_state;
  bool result = r->isPointInRange(n, offset, exception_state);
  return !exception_state.HadException() && result;
}

bool Range::intersectsNode(const Node& node) const {
  blink::Range* r = GetRange(*this);
  blink::Node* n = GetNode(node);
  if (!r || !n) {
    return false;
  }
  blink::DummyExceptionStateForTesting exception_state;
  bool result = r->intersectsNode(n, exception_state);
  return !exception_state.HadException() && result;
}

bool Range::deleteContents() const {
  blink::Range* r = GetRange(*this);
  if (!r) {
    return false;
  }
  blink::DummyExceptionStateForTesting exception_state;
  r->deleteContents(exception_state);
  return !exception_state.HadException();
}

DocumentFragment Range::extractContents() const {
  blink::Range* r = GetRange(*this);
  if (!r) {
    return DocumentFragment();
  }
  blink::DummyExceptionStateForTesting exception_state;
  blink::DocumentFragment* result = r->extractContents(exception_state);
  return Access::Wrap<DocumentFragment>(
      exception_state.HadException() ? nullptr : result);
}

DocumentFragment Range::cloneContents() const {
  blink::Range* r = GetRange(*this);
  if (!r) {
    return DocumentFragment();
  }
  blink::DummyExceptionStateForTesting exception_state;
  blink::DocumentFragment* result = r->cloneContents(exception_state);
  return Access::Wrap<DocumentFragment>(
      exception_state.HadException() ? nullptr : result);
}

bool Range::insertNode(const Node& node) const {
  return TryWithNode(*this, &blink::Range::insertNode, node);
}

bool Range::surroundContents(const Node& newParent) const {
  return TryWithNode(*this, &blink::Range::surroundContents, newParent);
}

DocumentFragment Range::createContextualFragment(std::string_view html) const {
  blink::Range* r = GetRange(*this);
  if (!r) {
    return DocumentFragment();
  }
  blink::DummyExceptionStateForTesting exception_state;
  blink::DocumentFragment* result = r->createContextualFragment(
      blink::MakeGarbageCollected<blink::V8UnionStringOrTrustedHTML>(
          ToBlink(html)),
      exception_state);
  return Access::Wrap<DocumentFragment>(
      exception_state.HadException() ? nullptr : result);
}

Range Range::cloneRange() const {
  blink::Range* r = GetRange(*this);
  return Access::WrapObject<Range>(r ? r->cloneRange() : nullptr);
}

std::string Range::toString() const {
  blink::Range* r = GetRange(*this);
  return r ? ToStd(r->toString()) : std::string();
}

DOMRect Range::getBoundingClientRect() const {
  blink::Range* r = GetRange(*this);
  return r ? internal::ToRect(*r->getBoundingClientRect()) : DOMRect();
}

std::vector<DOMRect> Range::getClientRects() const {
  blink::Range* r = GetRange(*this);
  return ToRects(r ? r->getClientRects() : nullptr);
}

// Selection ---------------------------------------------------------------------

namespace {

blink::DomSelection* GetSelectionObject(const Selection& handle) {
  return Access::GetObject<blink::DomSelection>(handle);
}

blink::LocalDOMWindow* GetWindow(const EventTarget& handle) {
  blink::EventTarget* target = Access::Get(handle);
  return target ? target->ToLocalDOMWindow() : nullptr;
}

}  // namespace

Selection Document::getSelection() const {
  auto* d = GetAs<blink::Document>(*this);
  // JavaScript: null for a document without a window.
  return Access::WrapObject<Selection>(d && d->domWindow() ? d->GetSelection()
                                                           : nullptr);
}

Selection Window::getSelection() const {
  blink::LocalDOMWindow* w = GetWindow(*this);
  return Access::WrapObject<Selection>(w ? w->getSelection() : nullptr);
}

Selection getSelection() {
  return window().getSelection();
}

Node Selection::anchorNode() const {
  blink::DomSelection* s = GetSelectionObject(*this);
  return Access::Wrap<Node>(s ? s->anchorNode() : nullptr);
}

unsigned Selection::anchorOffset() const {
  blink::DomSelection* s = GetSelectionObject(*this);
  return s ? s->anchorOffset() : 0;
}

Node Selection::focusNode() const {
  blink::DomSelection* s = GetSelectionObject(*this);
  return Access::Wrap<Node>(s ? s->focusNode() : nullptr);
}

unsigned Selection::focusOffset() const {
  blink::DomSelection* s = GetSelectionObject(*this);
  return s ? s->focusOffset() : 0;
}

bool Selection::isCollapsed() const {
  blink::DomSelection* s = GetSelectionObject(*this);
  return !s || s->isCollapsed();
}

unsigned Selection::rangeCount() const {
  blink::DomSelection* s = GetSelectionObject(*this);
  return s ? s->rangeCount() : 0;
}

std::string Selection::type() const {
  blink::DomSelection* s = GetSelectionObject(*this);
  return s ? ToStd(s->type()) : std::string();
}

std::string Selection::direction() const {
  blink::DomSelection* s = GetSelectionObject(*this);
  return s ? ToStd(s->direction()) : std::string();
}

std::string Selection::toString() const {
  blink::DomSelection* s = GetSelectionObject(*this);
  return s ? ToStd(s->toString()) : std::string();
}

Range Selection::getRangeAt(unsigned index) const {
  blink::DomSelection* s = GetSelectionObject(*this);
  if (!s) {
    return Range();
  }
  blink::DummyExceptionStateForTesting exception_state;
  blink::Range* range = s->getRangeAt(index, exception_state);
  return Access::WrapObject<Range>(exception_state.HadException() ? nullptr
                                                                  : range);
}

void Selection::addRange(const Range& range) const {
  blink::DomSelection* s = GetSelectionObject(*this);
  blink::Range* r = GetRange(range);
  if (s && r) {
    s->addRange(r);
  }
}

bool Selection::removeRange(const Range& range) const {
  blink::DomSelection* s = GetSelectionObject(*this);
  blink::Range* r = GetRange(range);
  if (!s || !r) {
    return false;
  }
  blink::DummyExceptionStateForTesting exception_state;
  s->removeRange(r, exception_state);
  return !exception_state.HadException();
}

void Selection::removeAllRanges() const {
  if (blink::DomSelection* s = GetSelectionObject(*this)) {
    s->removeAllRanges();
  }
}

bool Selection::collapse(const Node& node, unsigned offset) const {
  blink::DomSelection* s = GetSelectionObject(*this);
  if (!s) {
    return false;
  }
  blink::DummyExceptionStateForTesting exception_state;
  // As in JavaScript, null removes the selection.
  s->collapse(GetNode(node), offset, exception_state);
  return !exception_state.HadException();
}

bool Selection::collapseToStart() const {
  blink::DomSelection* s = GetSelectionObject(*this);
  if (!s) {
    return false;
  }
  blink::DummyExceptionStateForTesting exception_state;
  s->collapseToStart(exception_state);
  return !exception_state.HadException();
}

bool Selection::collapseToEnd() const {
  blink::DomSelection* s = GetSelectionObject(*this);
  if (!s) {
    return false;
  }
  blink::DummyExceptionStateForTesting exception_state;
  s->collapseToEnd(exception_state);
  return !exception_state.HadException();
}

bool Selection::extend(const Node& node, unsigned offset) const {
  blink::DomSelection* s = GetSelectionObject(*this);
  blink::Node* n = GetNode(node);
  if (!s || !n) {
    return false;
  }
  blink::DummyExceptionStateForTesting exception_state;
  s->extend(n, offset, exception_state);
  return !exception_state.HadException();
}

bool Selection::setBaseAndExtent(const Node& anchor,
                                 unsigned anchorOffset,
                                 const Node& focus,
                                 unsigned focusOffset) const {
  blink::DomSelection* s = GetSelectionObject(*this);
  blink::Node* a = GetNode(anchor);
  blink::Node* f = GetNode(focus);
  if (!s || !a || !f) {
    return false;
  }
  blink::DummyExceptionStateForTesting exception_state;
  s->setBaseAndExtent(a, anchorOffset, f, focusOffset, exception_state);
  return !exception_state.HadException();
}

bool Selection::selectAllChildren(const Node& node) const {
  blink::DomSelection* s = GetSelectionObject(*this);
  blink::Node* n = GetNode(node);
  if (!s || !n) {
    return false;
  }
  blink::DummyExceptionStateForTesting exception_state;
  s->selectAllChildren(n, exception_state);
  return !exception_state.HadException();
}

bool Selection::containsNode(const Node& node, bool allowPartial) const {
  blink::DomSelection* s = GetSelectionObject(*this);
  blink::Node* n = GetNode(node);
  return s && n && s->containsNode(n, allowPartial);
}

void Selection::deleteFromDocument() const {
  if (blink::DomSelection* s = GetSelectionObject(*this)) {
    s->deleteFromDocument();
  }
}

void Selection::modify(std::string_view alter,
                       std::string_view direction,
                       std::string_view granularity) const {
  if (blink::DomSelection* s = GetSelectionObject(*this)) {
    s->modify(ToBlink(alter), ToBlink(direction), ToBlink(granularity));
  }
}

// File, DataTransfer --------------------------------------------------------------

namespace {

blink::File* GetFile(const File& handle) {
  return Access::GetObject<blink::File>(handle);
}

blink::DataTransfer* GetTransfer(const DataTransfer& handle) {
  return Access::GetObject<blink::DataTransfer>(handle);
}

}  // namespace

std::string File::name() const {
  blink::File* f = GetFile(*this);
  return f ? ToStd(f->name()) : std::string();
}

std::string File::path() const {
  blink::File* f = GetFile(*this);
  return f && f->HasBackingFile() ? ToStd(f->GetPath()) : std::string();
}

std::string File::type() const {
  blink::File* f = GetFile(*this);
  return f ? ToStd(f->type()) : std::string();
}

uint64_t File::size() const {
  blink::File* f = GetFile(*this);
  return f ? f->size() : 0;
}

double File::lastModified() const {
  blink::File* f = GetFile(*this);
  return f ? static_cast<double>(f->lastModified()) : 0;
}

DataTransfer::DataTransfer() = default;

// static
DataTransfer DataTransfer::create() {
  return Access::WrapObject<DataTransfer>(blink::DataTransfer::Create());
}

std::string DataTransfer::dropEffect() const {
  blink::DataTransfer* t = GetTransfer(*this);
  return t ? ToStd(t->dropEffect()) : std::string();
}

void DataTransfer::setDropEffect(std::string_view effect) const {
  if (blink::DataTransfer* t = GetTransfer(*this)) {
    t->setDropEffect(ToAtomic(effect));
  }
}

std::string DataTransfer::effectAllowed() const {
  blink::DataTransfer* t = GetTransfer(*this);
  return t ? ToStd(t->effectAllowed()) : std::string();
}

void DataTransfer::setEffectAllowed(std::string_view effect) const {
  if (blink::DataTransfer* t = GetTransfer(*this)) {
    t->setEffectAllowed(ToAtomic(effect));
  }
}

std::vector<std::string> DataTransfer::types() const {
  std::vector<std::string> result;
  if (blink::DataTransfer* t = GetTransfer(*this)) {
    for (const blink::String& type : t->types()) {
      result.push_back(ToStd(type));
    }
  }
  return result;
}

std::string DataTransfer::getData(std::string_view format) const {
  blink::DataTransfer* t = GetTransfer(*this);
  return t ? ToStd(t->getData(ToBlink(format))) : std::string();
}

void DataTransfer::setData(std::string_view format,
                           std::string_view data) const {
  if (blink::DataTransfer* t = GetTransfer(*this)) {
    t->setData(ToBlink(format), ToBlink(data));
  }
}

void DataTransfer::clearData() const {
  if (blink::DataTransfer* t = GetTransfer(*this)) {
    t->clearData();
  }
}

void DataTransfer::clearData(std::string_view format) const {
  if (blink::DataTransfer* t = GetTransfer(*this)) {
    t->clearData(ToBlink(format));
  }
}

void DataTransfer::setDragImage(const Element& image, int x, int y) const {
  blink::DataTransfer* t = GetTransfer(*this);
  auto* e = GetAs<blink::Element>(image);
  if (t && e) {
    t->setDragImage(e, x, y);
  }
}

std::vector<File> DataTransfer::files() const {
  std::vector<File> result;
  blink::DataTransfer* t = GetTransfer(*this);
  blink::FileList* list = t ? t->files() : nullptr;
  for (unsigned i = 0; list && i < list->length(); ++i) {
    result.push_back(Access::WrapObject<File>(list->item(i)));
  }
  return result;
}

// Clipboard, Navigator ------------------------------------------------------------

Clipboard::Clipboard() = default;
Clipboard::~Clipboard() = default;
Clipboard::Clipboard(const Clipboard&) = default;
Clipboard& Clipboard::operator=(const Clipboard&) = default;

namespace {

blink::SystemClipboard* SystemClipboardOf(const EventTarget& handle) {
  blink::LocalDOMWindow* w = GetWindow(handle);
  blink::LocalFrame* frame = w ? w->GetFrame() : nullptr;
  return frame ? frame->GetSystemClipboard() : nullptr;
}

}  // namespace

std::string Clipboard::readText() const {
  blink::SystemClipboard* clipboard = SystemClipboardOf(window_);
  return clipboard ? ToStd(clipboard->ReadPlainText()) : std::string();
}

bool Clipboard::writeText(std::string_view text) const {
  blink::SystemClipboard* clipboard = SystemClipboardOf(window_);
  if (!clipboard) {
    return false;
  }
  clipboard->WritePlainText(ToBlink(text));
  clipboard->CommitWrite();
  return true;
}

Navigator::Navigator() = default;
Navigator::~Navigator() = default;
Navigator::Navigator(const Navigator&) = default;
Navigator& Navigator::operator=(const Navigator&) = default;

Clipboard Navigator::clipboard() const {
  Clipboard result;
  result.window_ = window_;
  return result;
}

Navigator Window::navigator() const {
  Navigator result;
  result.window_ = *this;
  return result;
}

Navigator navigator() {
  return window().navigator();
}

}  // namespace keno
