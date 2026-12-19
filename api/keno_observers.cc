// Copyright 2026 George Raftopoulos
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

// Implementation of KenoApi.h's MutationObserver, ResizeObserver and
// IntersectionObserver.
//
// Each has three parts: Blink's observer; a Blink delegate that knows only the
// page and an id; and the page's entry for that id, which holds the program's
// function (see keno_page.h).

#include <utility>

#include "kenochrome/api/keno_page.h"
#include "third_party/blink/renderer/bindings/core/v8/frozen_array.h"
#include "third_party/blink/renderer/bindings/core/v8/v8_intersection_observer_init.h"
#include "third_party/blink/renderer/bindings/core/v8/v8_mutation_observer_init.h"
#include "third_party/blink/renderer/bindings/core/v8/v8_resize_observer_box_options.h"
#include "third_party/blink/renderer/bindings/core/v8/v8_resize_observer_options.h"
#include "third_party/blink/renderer/bindings/core/v8/v8_union_document_element.h"
#include "third_party/blink/renderer/bindings/core/v8/v8_union_double_doublesequence.h"
#include "third_party/blink/renderer/core/dom/mutation_observer.h"
#include "third_party/blink/renderer/core/dom/mutation_record.h"
#include "third_party/blink/renderer/core/dom/static_node_list.h"
#include "third_party/blink/renderer/core/geometry/dom_rect_read_only.h"
#include "third_party/blink/renderer/core/intersection_observer/intersection_observer.h"
#include "third_party/blink/renderer/core/intersection_observer/intersection_observer_delegate.h"
#include "third_party/blink/renderer/core/intersection_observer/intersection_observer_entry.h"
#include "third_party/blink/renderer/core/resize_observer/resize_observer.h"
#include "third_party/blink/renderer/core/resize_observer/resize_observer_entry.h"
#include "third_party/blink/renderer/core/resize_observer/resize_observer_size.h"

namespace keno {

namespace internal {

// What an observer handle points to. When the last handle goes and nothing is
// being observed, the program's function goes too.
struct MutationObserverRef {
  MutationObserverRef(Owner o, int i) : owner(o), id(i) {}
  ~MutationObserverRef() {
    if (Page* page = Page::Get(owner)) {
      EraseSafely(page->mutation_observers, id);
    }
  }
  const Owner owner;
  const int id;
  blink::Persistent<blink::MutationObserver> observer;
};

struct ResizeObserverRef {
  ResizeObserverRef(Owner o, int i) : owner(o), id(i) {}
  ~ResizeObserverRef() {
    if (Page* page = Page::Get(owner)) {
      EraseSafely(page->resize_observers, id);
    }
  }
  const Owner owner;
  const int id;
  blink::Persistent<blink::ResizeObserver> observer;
};

struct IntersectionObserverRef {
  IntersectionObserverRef(Owner o, int i) : owner(o), id(i) {}
  ~IntersectionObserverRef() {
    if (Page* page = Page::Get(owner)) {
      EraseSafely(page->intersection_observers, id);
    }
  }
  const Owner owner;
  const int id;
  blink::Persistent<blink::IntersectionObserver> observer;
};

// static
MutationRecord Access::ToRecord(blink::MutationRecord& record) {
  auto to_vector = [](blink::StaticNodeList* list) {
    std::vector<Node> nodes;
    for (unsigned i = 0; list && i < list->length(); ++i) {
      nodes.push_back(Wrap<Node>(list->item(i)));
    }
    return nodes;
  };
  MutationRecord result;
  result.type_ = ToStd(record.type());
  result.target_ = Wrap<Node>(record.target());
  result.added_nodes_ = to_vector(record.addedNodes());
  result.removed_nodes_ = to_vector(record.removedNodes());
  result.previous_sibling_ = Wrap<Node>(record.previousSibling());
  result.next_sibling_ = Wrap<Node>(record.nextSibling());
  result.attribute_name_ = ToStd(record.attributeName());
  blink::String old_value = record.oldValue();
  if (!old_value.IsNull()) {
    result.old_value_ = ToStd(old_value);
  }
  return result;
}

// static
ResizeObserverEntry Access::ToEntry(const blink::ResizeObserverEntry& entry) {
  auto to_vector =
      [](const blink::FrozenArray<blink::ResizeObserverSize>& sizes) {
        std::vector<ResizeObserverSize> result;
        for (const auto& size : sizes.AsVector()) {
          result.push_back({.inlineSize = size->inlineSize(),
                            .blockSize = size->blockSize()});
        }
        return result;
      };
  ResizeObserverEntry result;
  result.target_ = Wrap<Element>(entry.target());
  result.content_rect_ = ToRect(*entry.contentRect());
  result.content_box_size_ = to_vector(entry.contentBoxSize());
  result.border_box_size_ = to_vector(entry.borderBoxSize());
  return result;
}

// static
IntersectionObserverEntry Access::ToEntry(
    const blink::IntersectionObserverEntry& entry) {
  IntersectionObserverEntry result;
  result.target_ = Wrap<Element>(entry.target());
  result.is_intersecting_ = entry.isIntersecting();
  result.intersection_ratio_ = entry.intersectionRatio();
  result.bounding_client_rect_ = ToRect(*entry.boundingClientRect());
  result.intersection_rect_ = ToRect(*entry.intersectionRect());
  if (blink::DOMRectReadOnly* root_bounds = entry.rootBounds()) {
    result.root_bounds_ = ToRect(*root_bounds);
  }
  result.time_ = entry.time();
  return result;
}

namespace {

// Calls the program's function for observer `id`, if it's still there.
template <typename Handle, typename Map, typename Entries>
void CallObserver(Owner owner,
                  int id,
                  Map Page::* observers,
                  const Entries& entries) {
  Page* page = Page::Get(owner);
  if (!page) {
    return;
  }
  Map& map = page->*observers;
  auto it = map.find(id);
  if (it == map.end()) {
    return;
  }
  // Copies, so they survive if the function disconnects the observer.
  auto callback = it->second.callback;
  Handle handle = Access::FromRef<Handle>(it->second.self.lock());
  ScopedOwner scoped_owner(owner);
  (*callback)(entries, handle);
}

// Keeps the observer alive while it watches something, or stops doing so.
template <typename Map, typename Ref>
void SetObserving(Map Page::* observers,
                  const std::shared_ptr<Ref>& ref,
                  bool observing) {
  Page* page = Page::Get(ref->owner);
  if (!page) {
    return;
  }
  auto it = (page->*observers).find(ref->id);
  if (it != (page->*observers).end()) {
    it->second.keep = observing ? ref : nullptr;
  }
}

// Adds the program's function to the current page. Null if there is none.
template <typename Ref, typename Map, typename Callback>
std::shared_ptr<Ref> NewObserver(Map Page::* observers, Callback callback) {
  Page* page = Page::Current();
  if (!page || !page->window() || !callback) {
    return nullptr;
  }
  auto ref = std::make_shared<Ref>(page->owner(), Page::NewId());
  auto& entry = (page->*observers)[ref->id];
  entry.callback = std::make_shared<Callback>(std::move(callback));
  entry.self = ref;
  return ref;
}

template <typename Entry, typename BlinkEntry>
std::vector<Entry> ToEntries(
    const blink::HeapVector<blink::Member<BlinkEntry>>& entries) {
  std::vector<Entry> result;
  for (const auto& entry : entries) {
    result.push_back(Access::ToEntry(*entry));
  }
  return result;
}

std::vector<MutationRecord> ToRecords(
    const blink::MutationRecordVector& records) {
  std::vector<MutationRecord> result;
  for (const auto& record : records) {
    result.push_back(Access::ToRecord(*record));
  }
  return result;
}

class KenoMutationDelegate final : public blink::MutationObserver::Delegate {
 public:
  KenoMutationDelegate(Owner owner, int id, blink::LocalDOMWindow* window)
      : owner_(owner), id_(id), window_(window) {}

  blink::ExecutionContext* GetExecutionContext() const override {
    return window_.Get();
  }

  void Deliver(const blink::MutationRecordVector& records,
               blink::MutationObserver&) override {
    CallObserver<MutationObserver>(owner_, id_, &Page::mutation_observers,
                                   ToRecords(records));
  }

  void Trace(blink::Visitor* visitor) const override {
    visitor->Trace(window_);
    Delegate::Trace(visitor);
  }

 private:
  const Owner owner_;
  const int id_;
  blink::Member<blink::LocalDOMWindow> window_;
};

class KenoResizeDelegate final : public blink::ResizeObserver::Delegate {
 public:
  KenoResizeDelegate(Owner owner, int id) : owner_(owner), id_(id) {}

  void OnResize(const blink::HeapVector<
                blink::Member<blink::ResizeObserverEntry>>& entries) override {
    CallObserver<ResizeObserver>(owner_, id_, &Page::resize_observers,
                                 ToEntries<ResizeObserverEntry>(entries));
  }

 private:
  const Owner owner_;
  const int id_;
};

class KenoIntersectionDelegate final
    : public blink::IntersectionObserverDelegate {
 public:
  KenoIntersectionDelegate(Owner owner, int id, blink::LocalDOMWindow* window)
      : owner_(owner), id_(id), window_(window) {}

  blink::IntersectionObserver::DeliveryBehavior GetDeliveryBehavior()
      const override {
    return blink::IntersectionObserver::kPostTaskToDeliver;  // as JavaScript
  }

  blink::ExecutionContext* GetExecutionContext() const override {
    return window_.Get();
  }

  void Deliver(const blink::HeapVector<
                   blink::Member<blink::IntersectionObserverEntry>>& entries,
               blink::IntersectionObserver&) override {
    CallObserver<IntersectionObserver>(
        owner_, id_, &Page::intersection_observers,
        ToEntries<IntersectionObserverEntry>(entries));
  }

  void Trace(blink::Visitor* visitor) const override {
    visitor->Trace(window_);
    IntersectionObserverDelegate::Trace(visitor);
  }

 private:
  const Owner owner_;
  const int id_;
  blink::Member<blink::LocalDOMWindow> window_;
};

}  // namespace

}  // namespace internal

using internal::Access;
using internal::GetAs;
using internal::GetNode;
using internal::Page;
using internal::SetObserving;
using internal::ToBlink;

// MutationObserver ------------------------------------------------------------------

MutationRecord::MutationRecord() = default;
MutationRecord::~MutationRecord() = default;
MutationRecord::MutationRecord(const MutationRecord&) = default;
MutationRecord& MutationRecord::operator=(const MutationRecord&) = default;

MutationObserver::MutationObserver() = default;
MutationObserver::~MutationObserver() = default;
MutationObserver::MutationObserver(const MutationObserver&) = default;
MutationObserver& MutationObserver::operator=(const MutationObserver&) =
    default;

MutationObserver::MutationObserver(Callback callback)
    : ref_(internal::NewObserver<internal::MutationObserverRef>(
          &Page::mutation_observers,
          std::move(callback))) {
  if (ref_) {
    ref_->observer = blink::MutationObserver::Create(
        blink::MakeGarbageCollected<internal::KenoMutationDelegate>(
            ref_->owner, ref_->id, Page::Get(ref_->owner)->window()));
  }
}

MutationObserver::operator bool() const {
  return ref_ != nullptr;
}

bool MutationObserver::observe(const Node& target,
                               const MutationObserverInit& options) const {
  blink::Node* node = GetNode(target);
  if (!ref_ || !node) {
    return false;
  }
  auto* init = blink::MutationObserverInit::Create();
  init->setChildList(options.childList);
  init->setSubtree(options.subtree);
  if (options.attributes) {
    init->setAttributes(*options.attributes);
  }
  if (options.characterData) {
    init->setCharacterData(*options.characterData);
  }
  // Only when used: setting them at all turns on the option they belong to.
  if (options.attributeOldValue) {
    init->setAttributeOldValue(true);
  }
  if (options.characterDataOldValue) {
    init->setCharacterDataOldValue(true);
  }
  if (!options.attributeFilter.empty()) {
    blink::Vector<blink::String> filter;
    for (const std::string& name : options.attributeFilter) {
      filter.push_back(ToBlink(name));
    }
    init->setAttributeFilter(std::move(filter));
  }
  blink::DummyExceptionStateForTesting exception_state;
  ref_->observer->observe(node, init, exception_state);
  if (exception_state.HadException()) {
    return false;
  }
  SetObserving(&Page::mutation_observers, ref_, true);
  return true;
}

void MutationObserver::disconnect() const {
  if (ref_) {
    ref_->observer->disconnect();
    SetObserving(&Page::mutation_observers, ref_, false);
  }
}

std::vector<MutationRecord> MutationObserver::takeRecords() const {
  return ref_ ? internal::ToRecords(ref_->observer->takeRecords())
              : std::vector<MutationRecord>();
}

// ResizeObserver --------------------------------------------------------------------

ResizeObserverEntry::ResizeObserverEntry() = default;
ResizeObserverEntry::~ResizeObserverEntry() = default;
ResizeObserverEntry::ResizeObserverEntry(const ResizeObserverEntry&) = default;
ResizeObserverEntry& ResizeObserverEntry::operator=(
    const ResizeObserverEntry&) = default;

ResizeObserver::ResizeObserver() = default;
ResizeObserver::~ResizeObserver() = default;
ResizeObserver::ResizeObserver(const ResizeObserver&) = default;
ResizeObserver& ResizeObserver::operator=(const ResizeObserver&) = default;

ResizeObserver::ResizeObserver(Callback callback)
    : ref_(internal::NewObserver<internal::ResizeObserverRef>(
          &Page::resize_observers,
          std::move(callback))) {
  if (ref_) {
    ref_->observer = blink::ResizeObserver::Create(
        Page::Get(ref_->owner)->window(),
        blink::MakeGarbageCollected<internal::KenoResizeDelegate>(ref_->owner,
                                                                  ref_->id));
  }
}

ResizeObserver::operator bool() const {
  return ref_ != nullptr;
}

bool ResizeObserver::observe(const Element& target,
                             const ResizeObserverOptions& options) const {
  auto* element = GetAs<blink::Element>(target);
  auto box = blink::V8ResizeObserverBoxOptions::Create(ToBlink(options.box));
  if (!ref_ || !element || !box) {
    return false;
  }
  auto* blink_options = blink::ResizeObserverOptions::Create();
  blink_options->setBox(*box);
  ref_->observer->observe(element, blink_options);
  SetObserving(&Page::resize_observers, ref_, true);
  return true;
}

void ResizeObserver::unobserve(const Element& target) const {
  auto* element = GetAs<blink::Element>(target);
  if (ref_ && element) {
    ref_->observer->unobserve(element);
  }
}

void ResizeObserver::disconnect() const {
  if (ref_) {
    ref_->observer->disconnect();
    SetObserving(&Page::resize_observers, ref_, false);
  }
}

// IntersectionObserver ----------------------------------------------------------------

IntersectionObserverEntry::IntersectionObserverEntry() = default;
IntersectionObserverEntry::~IntersectionObserverEntry() = default;
IntersectionObserverEntry::IntersectionObserverEntry(
    const IntersectionObserverEntry&) = default;
IntersectionObserverEntry& IntersectionObserverEntry::operator=(
    const IntersectionObserverEntry&) = default;

IntersectionObserver::IntersectionObserver() = default;
IntersectionObserver::~IntersectionObserver() = default;
IntersectionObserver::IntersectionObserver(const IntersectionObserver&) =
    default;
IntersectionObserver& IntersectionObserver::operator=(
    const IntersectionObserver&) = default;

IntersectionObserver::IntersectionObserver(
    Callback callback,
    const IntersectionObserverInit& options)
    : ref_(internal::NewObserver<internal::IntersectionObserverRef>(
          &Page::intersection_observers,
          std::move(callback))) {
  if (!ref_) {
    return;
  }
  auto* init = blink::IntersectionObserverInit::Create();
  if (auto* root = GetAs<blink::Element>(options.root)) {
    init->setRoot(
        blink::MakeGarbageCollected<blink::V8UnionDocumentOrElement>(root));
  }
  init->setRootMargin(ToBlink(options.rootMargin));
  if (!options.threshold.empty()) {
    blink::Vector<double> threshold;
    for (double value : options.threshold) {
      threshold.push_back(value);
    }
    init->setThreshold(
        blink::MakeGarbageCollected<blink::V8UnionDoubleOrDoubleSequence>(
            std::move(threshold)));
  }
  auto* delegate =
      blink::MakeGarbageCollected<internal::KenoIntersectionDelegate>(
          ref_->owner, ref_->id, Page::Get(ref_->owner)->window());
  blink::DummyExceptionStateForTesting exception_state;
  ref_->observer = blink::IntersectionObserver::Create(
      init, *delegate, std::nullopt, exception_state);
  if (exception_state.HadException() || !ref_->observer) {
    ref_ = nullptr;
  }
}

IntersectionObserver::operator bool() const {
  return ref_ != nullptr;
}

bool IntersectionObserver::observe(const Element& target) const {
  auto* element = GetAs<blink::Element>(target);
  if (!ref_ || !element) {
    return false;
  }
  blink::DummyExceptionStateForTesting exception_state;
  ref_->observer->observe(element, exception_state);
  if (exception_state.HadException()) {
    return false;
  }
  SetObserving(&Page::intersection_observers, ref_, true);
  return true;
}

void IntersectionObserver::unobserve(const Element& target) const {
  auto* element = GetAs<blink::Element>(target);
  if (ref_ && element) {
    blink::DummyExceptionStateForTesting exception_state;
    ref_->observer->unobserve(element, exception_state);
  }
}

void IntersectionObserver::disconnect() const {
  if (ref_) {
    blink::DummyExceptionStateForTesting exception_state;
    ref_->observer->disconnect(exception_state);
    SetObserving(&Page::intersection_observers, ref_, false);
  }
}

std::vector<IntersectionObserverEntry> IntersectionObserver::takeRecords()
    const {
  if (!ref_) {
    return {};
  }
  blink::DummyExceptionStateForTesting exception_state;
  return internal::ToEntries<IntersectionObserverEntry>(
      ref_->observer->takeRecords(exception_state));
}

}  // namespace keno
