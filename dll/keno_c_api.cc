// Copyright 2026 George Raftopoulos
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

// The parts of kenochrome.dll's C interface that tools/gen_c_api.py doesn't
// write: starting the engine, references, the program's functions, observers.

#include "kenochrome/dll/keno_c_api.h"

#include <any>
#include <functional>
#include <list>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "base/logging.h"
#include "base/memory/raw_ptr_exclusion.h"
#include "kenochrome/dll/keno_c_api_convert.h"

struct KenoListener {
  keno::EventListener value;
};
struct KenoChannel {
  std::shared_ptr<keno::internal::ChannelRef> ref;
};
struct KenoMutationObserver {
  keno::MutationObserver value;
};
struct KenoResizeObserver {
  keno::ResizeObserver value;
};
struct KenoIntersectionObserver {
  keno::IntersectionObserver value;
};

using namespace keno;  // NOLINT: the names in KenoApi.h
using internal::Access;
using internal::In;
using internal::InList;
using internal::Lent;
using internal::Out;
using internal::ToC;

namespace {

// The program's kenoMain(), set once by keno_run().
void (*g_main)(void* data, const KenoTarget* document) = nullptr;
void* g_main_data = nullptr;

// Data of the program, with the function that frees it.
std::shared_ptr<void> Own(void* data, void (*release)(void*)) {
  return std::shared_ptr<void>(data, [release](void* d) {
    if (release) {
      release(d);
    }
  });
}

// One of the program's functions as a std::function. `Function` is its
// signature without the data. Empty if the program gave none.
template <typename Function, typename Callback>
std::function<Function> ToFunction(const Callback& callback) {
  std::shared_ptr<void> data = Own(callback.data, callback.release);
  if (!callback.call) {
    return nullptr;
  }
  return [call = callback.call, data](auto... arguments) {
    call(data.get(), arguments...);
  };
}

// Observer reports ---------------------------------------------------------------

// A list of nodes for a C struct.
class LentList {
 public:
  explicit LentList(const std::vector<Node>& nodes) {
    for (const Node& node : nodes) {
      lent_.emplace_back(node);
      pointers_.push_back(lent_.back().get());
    }
  }
  const KenoTarget* const* data() const { return pointers_.data(); }
  size_t size() const { return pointers_.size(); }

 private:
  std::list<Lent> lent_;  // Its items never move.
  // Into lent_.
  RAW_PTR_EXCLUSION std::vector<const KenoTarget*> pointers_;
};

// Each of these owns what its C struct points to. It points into the report
// that it was made from, which must outlive it.
struct CMutationRecord {
  using Struct = KenoMutationRecord;

  explicit CMutationRecord(const MutationRecord& record)
      : target(record.target()),
        added(record.addedNodes()),
        removed(record.removedNodes()),
        previous(record.previousSibling()),
        next(record.nextSibling()),
        value{.type = ToC(record.type()),
              .target = target.get(),
              .addedNodes = added.data(),
              .addedNodesCount = added.size(),
              .removedNodes = removed.data(),
              .removedNodesCount = removed.size(),
              .previousSibling = previous.get(),
              .nextSibling = next.get(),
              .attributeName = ToC(record.attributeName()),
              .oldValue = record.oldValue() ? &old_value : nullptr} {
    if (record.oldValue()) {
      old_value = ToC(*record.oldValue());
    }
  }

  Lent target;
  LentList added;
  LentList removed;
  Lent previous;
  Lent next;
  KenoStr old_value = {};
  KenoMutationRecord value;
};

std::vector<KenoResizeObserverSize> ToSizes(
    const std::vector<ResizeObserverSize>& sizes) {
  std::vector<KenoResizeObserverSize> result;
  for (const ResizeObserverSize& size : sizes) {
    result.push_back({size.inlineSize, size.blockSize});
  }
  return result;
}

struct CResizeEntry {
  using Struct = KenoResizeObserverEntry;

  explicit CResizeEntry(const ResizeObserverEntry& entry)
      : target(entry.target()),
        content(ToSizes(entry.contentBoxSize())),
        border(ToSizes(entry.borderBoxSize())),
        value{.target = target.get(),
              .contentRect = Out(entry.contentRect()),
              .contentBoxSize = content.data(),
              .contentBoxSizeCount = content.size(),
              .borderBoxSize = border.data(),
              .borderBoxSizeCount = border.size()} {}

  Lent target;
  std::vector<KenoResizeObserverSize> content;
  std::vector<KenoResizeObserverSize> border;
  KenoResizeObserverEntry value;
};

struct CIntersectionEntry {
  using Struct = KenoIntersectionObserverEntry;

  explicit CIntersectionEntry(const IntersectionObserverEntry& entry)
      : target(entry.target()),
        root_bounds(Out(entry.rootBounds().value_or(DOMRect()))),
        value{.target = target.get(),
              .isIntersecting = entry.isIntersecting(),
              .intersectionRatio = entry.intersectionRatio(),
              .boundingClientRect = Out(entry.boundingClientRect()),
              .intersectionRect = Out(entry.intersectionRect()),
              .rootBounds = entry.rootBounds() ? &root_bounds : nullptr,
              .time = entry.time()} {}

  Lent target;
  KenoRect root_bounds;
  KenoIntersectionObserverEntry value;
};

// Calls `use` with the reports as an array of C structs.
template <typename CReport, typename Report, typename Use>
void WithReports(const std::vector<Report>& reports, const Use& use) {
  std::list<CReport> owners;  // Its items never move.
  std::vector<typename CReport::Struct> structs;
  for (const Report& report : reports) {
    owners.emplace_back(report);
    structs.push_back(owners.back().value);
  }
  use(structs.data(), structs.size());
}

// The program's function for an observer, as KenoApi.h's observers want it.
template <typename CReport, typename CObserver, typename Observer,
          typename Callback>
typename Observer::Callback ToObserverFunction(const Callback& callback) {
  std::shared_ptr<void> data = Own(callback.data, callback.release);
  if (!callback.call) {
    return nullptr;
  }
  return [call = callback.call, data](const auto& reports,
                                      const Observer& observer) {
    CObserver c_observer{observer};
    WithReports<CReport>(reports, [&](const auto* structs, size_t count) {
      call(data.get(), structs, count, &c_observer);
    });
  };
}

template <typename CObserver, typename Observer>
CObserver* NewObserver(Observer observer) {
  return observer ? new CObserver{std::move(observer)} : nullptr;
}

}  // namespace

// The engine calls this for each page; it's the program's kenoMain() that
// answers. A program built together with the engine defines its own instead.
void kenoMain(Document document) {
  g_main(g_main_data, Lent(document).get());
}

extern "C" {

int keno_run(const KenoRunOptions* options) {
  // The version comes first: if it differs, the rest may have another layout.
  if (options->version != KENO_C_API_VERSION) {
    LOG(ERROR) << "keno::run(): the program was compiled with a different "
                  "version of KenoApi.h than kenochrome.dll. Compile it again "
                  "with the headers of this DLL.";
    return KENO_RUN_REFUSED;
  }
  if (!options->singleProcess) {
    LOG(ERROR) << "keno::run(): kenochrome.dll only works in a single process. "
                  "Set singleProcess to true.";
    return KENO_RUN_REFUSED;
  }
  if (!options->main) {
    LOG(ERROR) << "keno_run(): no main function.";
    return KENO_RUN_REFUSED;
  }
  if (g_main) {
    LOG(ERROR) << "keno::run() can be called only once.";
    return KENO_RUN_REFUSED;
  }
  g_main = options->main;
  g_main_data = options->mainData;
  return run(options->argc, options->argv,
             {.page = std::string(In(options->page)),
              .singleProcess = true,
              .gpu = options->gpu,
              .hideUntilReady = options->hideUntilReady});
}

// Scripts ----------------------------------------------------------------------

void keno_scripts_handle(KenoStr match, KenoScriptCallback handler) {
  std::shared_ptr<void> data = Own(handler.data, handler.release);
  ScriptHandler function;
  if (handler.call) {
    function = [call = handler.call, data](const ScriptContext& script) {
      Lent element(script.element());
      KenoScript c_script = {element.get(), ToC(script.path())};
      call(data.get(), &c_script);
    };
  }
  scripts::handle(In(match), std::move(function));
}

void keno_script_source(const KenoTarget* element, KenoStrSink result) {
  std::string source = internal::ReadScript(In<Element>(element));
  result.add(result.context, ToC(source));
}

// References -------------------------------------------------------------------

KenoTarget* keno_target_retain(const KenoTarget* target) {
  return target ? new KenoTarget(*target) : nullptr;
}
void keno_target_release(KenoTarget* target) {
  delete target;
}
KenoEvent* keno_event_retain(const KenoEvent* event) {
  return event ? new KenoEvent(*event) : nullptr;
}
void keno_event_release(KenoEvent* event) {
  delete event;
}
KenoObject* keno_object_retain(const KenoObject* object) {
  return object ? new KenoObject(*object) : nullptr;
}
void keno_object_release(KenoObject* object) {
  delete object;
}
void keno_style_release(KenoStyle* style) {
  delete style;
}
void keno_listener_release(KenoListener* listener) {
  delete listener;
}

bool keno_target_equals(const KenoTarget* a, const KenoTarget* b) {
  return In<EventTarget>(a) == In<EventTarget>(b);
}
bool keno_object_equals(const KenoObject* a, const KenoObject* b) {
  return In<internal::ObjectHandle>(a) == In<internal::ObjectHandle>(b);
}

// Events -----------------------------------------------------------------------

KenoEvent* keno_Event_new(KenoStr type, const KenoEventInit* init) {
  return Out(Event(In(type), In(*init)));
}

KenoEvent* keno_CustomEvent_new(KenoStr type,
                                const KenoEventInit* init,
                                void* detail,
                                void (*release)(void* detail)) {
  return Out(CustomEvent(In(type), {.bubbles = init->bubbles,
                                    .cancelable = init->cancelable,
                                    .composed = init->composed,
                                    .detail = Own(detail, release)}));
}

void* keno_CustomEvent_detail(const KenoEvent* event) {
  std::any detail = In<CustomEvent>(event).detail();
  // The event keeps the data after this copy is gone.
  auto* data = std::any_cast<std::shared_ptr<void>>(&detail);
  return data ? data->get() : nullptr;
}

KenoListener* keno_EventTarget_addEventListener(
    const KenoTarget* self,
    KenoStr type,
    KenoEventCallback listener,
    const KenoAddEventListenerOptions* options) {
  std::shared_ptr<void> data = Own(listener.data, listener.release);
  EventCallback callback;
  if (listener.call) {
    callback = [call = listener.call, data](Event& event) {
      KenoEvent lent{Access::RefOf(event)};
      call(data.get(), &lent);
    };
  }
  EventListener added = In<EventTarget>(self).addEventListener(
      In(type), std::move(callback), In(*options));
  return added ? new KenoListener{std::move(added)} : nullptr;
}

void keno_EventTarget_removeEventListener(const KenoTarget* self,
                                          KenoStr type,
                                          const KenoListener* listener,
                                          bool useCapture) {
  if (listener) {
    In<EventTarget>(self).removeEventListener(In(type), listener->value,
                                              useCapture);
  }
}

// Creating objects ---------------------------------------------------------------

KenoObject* keno_CSSStyleSheet_new(KenoStr cssText,
                                   const KenoCSSStyleSheetInit* options) {
  return Out(CSSStyleSheet(In(cssText), In(*options)));
}

KenoObject* keno_DataTransfer_new(void) {
  return Out(DataTransfer::create());
}

KenoTarget* keno_Element_animate(const KenoTarget* self,
                                 const KenoKeyframe* keyframes,
                                 size_t keyframesCount,
                                 const KenoKeyframeAnimationOptions* options) {
  std::vector<Keyframe> list;
  // SAFETY: part of the C interface's contract, here and below.
  for (const KenoKeyframe& keyframe :
       UNSAFE_BUFFERS(base::span(keyframes, keyframesCount))) {
    Keyframe::Properties properties;
    for (const KenoKeyframeProperty& property : UNSAFE_BUFFERS(
             base::span(keyframe.properties, keyframe.propertiesCount))) {
      properties.emplace_back(In(property.name), In(property.value));
    }
    list.emplace_back(std::move(properties),
                      KeyframeOptions{.offset = In(keyframe.offset),
                                      .easing = In(keyframe.easing),
                                      .composite = In(keyframe.composite)});
  }
  return Out(In<Element>(self).animate(list, In(*options)));
}

// Window -----------------------------------------------------------------------

KenoTarget* keno_window(void) {
  return Out(window());
}

int keno_Window_setTimeout(const KenoTarget* self,
                           KenoCallback callback,
                           double delay) {
  return In<Window>(self).setTimeout(ToFunction<void()>(callback), delay);
}

int keno_Window_setInterval(const KenoTarget* self,
                            KenoCallback callback,
                            double delay) {
  return In<Window>(self).setInterval(ToFunction<void()>(callback), delay);
}

int keno_Window_requestAnimationFrame(const KenoTarget* self,
                                      KenoFrameCallback callback) {
  return In<Window>(self).requestAnimationFrame(
      ToFunction<void(double)>(callback));
}

// Channels ---------------------------------------------------------------------

KenoChannel* keno_channel_open(KenoMessageCallback receive) {
  auto channel = internal::OpenChannel(ToFunction<void(void*)>(receive));
  return channel ? new KenoChannel{std::move(channel)} : nullptr;
}

bool keno_channel_post(const KenoChannel* channel,
                       void* message,
                       void (*release)(void* message)) {
  std::shared_ptr<void> owned = Own(message, release);
  return channel && internal::PostToChannel(channel->ref, std::move(owned));
}

void keno_channel_close(const KenoChannel* channel) {
  if (channel) {
    internal::CloseChannel(channel->ref);
  }
}

KenoChannel* keno_channel_retain(const KenoChannel* channel) {
  return channel ? new KenoChannel(*channel) : nullptr;
}

void keno_channel_release(KenoChannel* channel) {
  delete channel;
}

// Observers --------------------------------------------------------------------

KenoMutationObserver* keno_MutationObserver_new(KenoMutationCallback callback) {
  return NewObserver<KenoMutationObserver>(MutationObserver(
      ToObserverFunction<CMutationRecord, KenoMutationObserver,
                         MutationObserver>(callback)));
}

bool keno_MutationObserver_observe(const KenoMutationObserver* self,
                                   const KenoTarget* target,
                                   const KenoMutationObserverInit* options) {
  return self && self->value.observe(In<Node>(target), In(*options));
}

void keno_MutationObserver_disconnect(const KenoMutationObserver* self) {
  if (self) {
    self->value.disconnect();
  }
}

void keno_MutationObserver_takeRecords(const KenoMutationObserver* self,
                                       KenoMutationRecordSink result) {
  if (self) {
    WithReports<CMutationRecord>(
        self->value.takeRecords(),
        [&](const KenoMutationRecord* records, size_t count) {
          result.add(result.context, records, count);
        });
  }
}

KenoMutationObserver* keno_MutationObserver_retain(
    const KenoMutationObserver* self) {
  return self ? new KenoMutationObserver(*self) : nullptr;
}

void keno_MutationObserver_release(KenoMutationObserver* self) {
  delete self;
}

KenoResizeObserver* keno_ResizeObserver_new(KenoResizeCallback callback) {
  return NewObserver<KenoResizeObserver>(ResizeObserver(
      ToObserverFunction<CResizeEntry, KenoResizeObserver, ResizeObserver>(
          callback)));
}

bool keno_ResizeObserver_observe(const KenoResizeObserver* self,
                                 const KenoTarget* target,
                                 const KenoResizeObserverOptions* options) {
  return self && self->value.observe(In<Element>(target), In(*options));
}

void keno_ResizeObserver_unobserve(const KenoResizeObserver* self,
                                   const KenoTarget* target) {
  if (self) {
    self->value.unobserve(In<Element>(target));
  }
}

void keno_ResizeObserver_disconnect(const KenoResizeObserver* self) {
  if (self) {
    self->value.disconnect();
  }
}

KenoResizeObserver* keno_ResizeObserver_retain(const KenoResizeObserver* self) {
  return self ? new KenoResizeObserver(*self) : nullptr;
}

void keno_ResizeObserver_release(KenoResizeObserver* self) {
  delete self;
}

KenoIntersectionObserver* keno_IntersectionObserver_new(
    KenoIntersectionCallback callback,
    const KenoIntersectionObserverInit* options) {
  return NewObserver<KenoIntersectionObserver>(IntersectionObserver(
      ToObserverFunction<CIntersectionEntry, KenoIntersectionObserver,
                         IntersectionObserver>(callback),
      In(*options)));
}

bool keno_IntersectionObserver_observe(const KenoIntersectionObserver* self,
                                       const KenoTarget* target) {
  return self && self->value.observe(In<Element>(target));
}

void keno_IntersectionObserver_unobserve(const KenoIntersectionObserver* self,
                                         const KenoTarget* target) {
  if (self) {
    self->value.unobserve(In<Element>(target));
  }
}

void keno_IntersectionObserver_disconnect(
    const KenoIntersectionObserver* self) {
  if (self) {
    self->value.disconnect();
  }
}

void keno_IntersectionObserver_takeRecords(
    const KenoIntersectionObserver* self,
    KenoIntersectionObserverEntrySink result) {
  if (self) {
    WithReports<CIntersectionEntry>(
        self->value.takeRecords(),
        [&](const KenoIntersectionObserverEntry* entries, size_t count) {
          result.add(result.context, entries, count);
        });
  }
}

KenoIntersectionObserver* keno_IntersectionObserver_retain(
    const KenoIntersectionObserver* self) {
  return self ? new KenoIntersectionObserver(*self) : nullptr;
}

void keno_IntersectionObserver_release(KenoIntersectionObserver* self) {
  delete self;
}

}  // extern "C"
