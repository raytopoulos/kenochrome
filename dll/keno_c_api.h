// Copyright 2026 George Raftopoulos
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

// kenochrome.dll's C interface.
//
// C++ programs don't use this directly: they include api/KenoApi.h, whose
// classes call these functions. It exists because C++ types such as
// std::string differ between compilers and standard libraries, while plain C
// functions work between all of them. Other languages can use it too.
//
// Rules:
// - Text is UTF-8 with a length (KenoStr); it needs no ending zero.
// - Handles (KenoTarget*...) are owned references, opaque to the program. NULL
//   is JavaScript's null and is valid everywhere.
// - A handle that a function returns is yours: give it to the matching release
//   function. Anything passed to one of your functions is only lent for the
//   duration of the call; keep a handle with the matching retain function.
// - Texts and lists are returned through a sink: a function of yours that gets
//   each item (for a text, once). So no memory is allocated on one side and
//   freed on the other.
// - Your functions must not throw C++ exceptions.
// - Everything belongs to the page's main thread, as in KenoApi.h, except
//   keno_run() and the keno_channel functions other than keno_channel_open().

#ifndef KENOCHROME_DLL_KENO_C_API_H_
#define KENOCHROME_DLL_KENO_C_API_H_

#include <stddef.h>
#include <stdint.h>
#ifndef __cplusplus
#include <stdbool.h>
#endif

#if !defined(_WIN32)
#define KENO_C_API __attribute__((visibility("default")))
#elif defined(KENO_DLL_IMPLEMENTATION)
#define KENO_C_API __declspec(dllexport)
#else
#define KENO_C_API __declspec(dllimport)
#endif

#ifdef __cplusplus
extern "C" {
#endif

// Handles to the engine's objects.
typedef struct KenoTarget KenoTarget;      // EventTarget: nodes, window...
typedef struct KenoEvent KenoEvent;        // Event
typedef struct KenoObject KenoObject;      // Range, Selection, CSSRule...
typedef struct KenoStyle KenoStyle;        // CSSStyleDeclaration
typedef struct KenoListener KenoListener;  // an added event listener
typedef struct KenoChannel KenoChannel;
typedef struct KenoMutationObserver KenoMutationObserver;
typedef struct KenoResizeObserver KenoResizeObserver;
typedef struct KenoIntersectionObserver KenoIntersectionObserver;

typedef struct KenoStr {
  const char* data;
  size_t size;
} KenoStr;

typedef struct KenoRect {
  double x;
  double y;
  double width;
  double height;
} KenoRect;

// A node or a text, for append(), before()...
typedef struct KenoNodeOrString {
  bool isText;
  const KenoTarget* node;
  KenoStr text;
} KenoNodeOrString;

// Sinks: `add` is called with `context` and each item.
typedef struct KenoStrSink {
  void* context;
  void (*add)(void* context, KenoStr text);
} KenoStrSink;

typedef struct KenoTargetSink {
  void* context;
  void (*add)(void* context, const KenoTarget* target);
} KenoTargetSink;

typedef struct KenoObjectSink {
  void* context;
  void (*add)(void* context, const KenoObject* object);
} KenoObjectSink;

typedef struct KenoRectSink {
  void* context;
  void (*add)(void* context, KenoRect rect);
} KenoRectSink;

// Functions of the program. `data` is passed back to `call`. When the engine no
// longer needs the function it calls `release(data)`, once, also if the call
// that was given the function failed. `release` may be NULL.
typedef struct KenoCallback {
  void* data;
  void (*call)(void* data);
  void (*release)(void* data);
} KenoCallback;

typedef struct KenoFrameCallback {
  void* data;
  void (*call)(void* data, double time);
  void (*release)(void* data);
} KenoFrameCallback;

typedef struct KenoEventCallback {
  void* data;
  void (*call)(void* data, const KenoEvent* event);
  void (*release)(void* data);
} KenoEventCallback;

typedef struct KenoMessageCallback {
  void* data;
  void (*call)(void* data, void* message);
  void (*release)(void* data);
} KenoMessageCallback;

// What observers report.
typedef struct KenoMutationRecord {
  KenoStr type;
  const KenoTarget* target;
  const KenoTarget* const* addedNodes;
  size_t addedNodesCount;
  const KenoTarget* const* removedNodes;
  size_t removedNodesCount;
  const KenoTarget* previousSibling;
  const KenoTarget* nextSibling;
  KenoStr attributeName;
  const KenoStr* oldValue;  // NULL: none
} KenoMutationRecord;

typedef struct KenoResizeObserverSize {
  double inlineSize;
  double blockSize;
} KenoResizeObserverSize;

typedef struct KenoResizeObserverEntry {
  const KenoTarget* target;
  KenoRect contentRect;
  const KenoResizeObserverSize* contentBoxSize;
  size_t contentBoxSizeCount;
  const KenoResizeObserverSize* borderBoxSize;
  size_t borderBoxSizeCount;
} KenoResizeObserverEntry;

typedef struct KenoIntersectionObserverEntry {
  const KenoTarget* target;
  bool isIntersecting;
  double intersectionRatio;
  KenoRect boundingClientRect;
  KenoRect intersectionRect;
  const KenoRect* rootBounds;  // NULL: none
  double time;
} KenoIntersectionObserverEntry;

typedef struct KenoMutationCallback {
  void* data;
  void (*call)(void* data,
               const KenoMutationRecord* records,
               size_t count,
               const KenoMutationObserver* observer);
  void (*release)(void* data);
} KenoMutationCallback;

typedef struct KenoResizeCallback {
  void* data;
  void (*call)(void* data,
               const KenoResizeObserverEntry* entries,
               size_t count,
               const KenoResizeObserver* observer);
  void (*release)(void* data);
} KenoResizeCallback;

typedef struct KenoIntersectionCallback {
  void* data;
  void (*call)(void* data,
               const KenoIntersectionObserverEntry* entries,
               size_t count,
               const KenoIntersectionObserver* observer);
  void (*release)(void* data);
} KenoIntersectionCallback;

// Called once, with everything.
typedef struct KenoMutationRecordSink {
  void* context;
  void (*add)(void* context, const KenoMutationRecord* records, size_t count);
} KenoMutationRecordSink;

typedef struct KenoIntersectionObserverEntrySink {
  void* context;
  void (*add)(void* context,
              const KenoIntersectionObserverEntry* entries,
              size_t count);
} KenoIntersectionObserverEntrySink;

typedef struct KenoKeyframeProperty {
  KenoStr name;
  KenoStr value;
} KenoKeyframeProperty;

typedef struct KenoKeyframe {
  const KenoKeyframeProperty* properties;
  size_t propertiesCount;
  const double* offset;  // NULL: evenly spaced
  KenoStr easing;
  KenoStr composite;
} KenoKeyframe;

// A <script> element that is about to run; see ScriptContext in KenoApi.h.
typedef struct KenoScript {
  const KenoTarget* element;
  KenoStr path;
} KenoScript;

typedef struct KenoScriptCallback {
  void* data;
  void (*call)(void* data, const KenoScript* script);
  void (*release)(void* data);
} KenoScriptCallback;

// How keno_run() starts the engine; see LaunchOptions and run() in KenoApi.h.
typedef struct KenoRunOptions {
  uint32_t version;  // KENO_C_API_VERSION
  int argc;
  char** argv;
  KenoStr page;
  bool singleProcess;  // must be true
  bool gpu;
  bool hideUntilReady;
  // The program's kenoMain().
  void* mainData;
  void (*main)(void* data, const KenoTarget* document);
} KenoRunOptions;

// The ordinary methods, and the option structs used below.
#include "keno_c_api_dom.h"

// Opens the window and returns when it is closed, with the program's exit code.
// Returns KENO_RUN_REFUSED without starting if it can't use `options`; the
// debugger's output window says why.
#define KENO_RUN_REFUSED (-1000)
KENO_C_API int keno_run(const KenoRunOptions* options);

// See scripts::handle() and ScriptContext::source() in KenoApi.h.
KENO_C_API void keno_scripts_handle(KenoStr match, KenoScriptCallback handler);
KENO_C_API void keno_script_source(const KenoTarget* element,
                                   KenoStrSink result);

// retain: another reference to the same object. release: the end of one.
KENO_C_API KenoTarget* keno_target_retain(const KenoTarget* target);
KENO_C_API void keno_target_release(KenoTarget* target);
KENO_C_API KenoEvent* keno_event_retain(const KenoEvent* event);
KENO_C_API void keno_event_release(KenoEvent* event);
KENO_C_API KenoObject* keno_object_retain(const KenoObject* object);
KENO_C_API void keno_object_release(KenoObject* object);
KENO_C_API void keno_style_release(KenoStyle* style);
KENO_C_API void keno_listener_release(KenoListener* listener);

// Whether both refer to the same object (=== in JavaScript).
KENO_C_API bool keno_target_equals(const KenoTarget* a, const KenoTarget* b);
KENO_C_API bool keno_object_equals(const KenoObject* a, const KenoObject* b);

// Events.
KENO_C_API KenoEvent* keno_Event_new(KenoStr type, const KenoEventInit* init);
// `release(detail)` is called when the event is gone; it may be NULL.
KENO_C_API KenoEvent* keno_CustomEvent_new(KenoStr type,
                                           const KenoEventInit* init,
                                           void* detail,
                                           void (*release)(void* detail));
// NULL if the event isn't from keno_CustomEvent_new().
KENO_C_API void* keno_CustomEvent_detail(const KenoEvent* event);
KENO_C_API KenoListener* keno_EventTarget_addEventListener(
    const KenoTarget* self,
    KenoStr type,
    KenoEventCallback listener,
    const KenoAddEventListenerOptions* options);
KENO_C_API void keno_EventTarget_removeEventListener(
    const KenoTarget* self,
    KenoStr type,
    const KenoListener* listener,
    bool useCapture);

// Creating objects.
KENO_C_API KenoObject* keno_CSSStyleSheet_new(
    KenoStr cssText,
    const KenoCSSStyleSheetInit* options);
KENO_C_API KenoObject* keno_DataTransfer_new(void);
KENO_C_API KenoTarget* keno_Element_animate(
    const KenoTarget* self,
    const KenoKeyframe* keyframes,
    size_t keyframesCount,
    const KenoKeyframeAnimationOptions* options);

// The window of the page whose code is running, or NULL.
KENO_C_API KenoTarget* keno_window(void);
KENO_C_API int keno_Window_setTimeout(const KenoTarget* self,
                                      KenoCallback callback,
                                      double delay);
KENO_C_API int keno_Window_setInterval(const KenoTarget* self,
                                       KenoCallback callback,
                                       double delay);
KENO_C_API int keno_Window_requestAnimationFrame(const KenoTarget* self,
                                                 KenoFrameCallback callback);

// Channels. `release(message)` is called after the message was received or
// dropped, on either thread; it may be NULL. post() returns false if closed.
KENO_C_API KenoChannel* keno_channel_open(KenoMessageCallback receive);
KENO_C_API bool keno_channel_post(const KenoChannel* channel,
                                  void* message,
                                  void (*release)(void* message));
KENO_C_API void keno_channel_close(const KenoChannel* channel);
KENO_C_API KenoChannel* keno_channel_retain(const KenoChannel* channel);
KENO_C_API void keno_channel_release(KenoChannel* channel);

// Observers.
KENO_C_API KenoMutationObserver* keno_MutationObserver_new(
    KenoMutationCallback callback);
KENO_C_API bool keno_MutationObserver_observe(
    const KenoMutationObserver* self,
    const KenoTarget* target,
    const KenoMutationObserverInit* options);
KENO_C_API void keno_MutationObserver_disconnect(
    const KenoMutationObserver* self);
KENO_C_API void keno_MutationObserver_takeRecords(
    const KenoMutationObserver* self,
    KenoMutationRecordSink result);
KENO_C_API KenoMutationObserver* keno_MutationObserver_retain(
    const KenoMutationObserver* self);
KENO_C_API void keno_MutationObserver_release(KenoMutationObserver* self);

KENO_C_API KenoResizeObserver* keno_ResizeObserver_new(
    KenoResizeCallback callback);
KENO_C_API bool keno_ResizeObserver_observe(
    const KenoResizeObserver* self,
    const KenoTarget* target,
    const KenoResizeObserverOptions* options);
KENO_C_API void keno_ResizeObserver_unobserve(const KenoResizeObserver* self,
                                              const KenoTarget* target);
KENO_C_API void keno_ResizeObserver_disconnect(const KenoResizeObserver* self);
KENO_C_API KenoResizeObserver* keno_ResizeObserver_retain(
    const KenoResizeObserver* self);
KENO_C_API void keno_ResizeObserver_release(KenoResizeObserver* self);

KENO_C_API KenoIntersectionObserver* keno_IntersectionObserver_new(
    KenoIntersectionCallback callback,
    const KenoIntersectionObserverInit* options);
KENO_C_API bool keno_IntersectionObserver_observe(
    const KenoIntersectionObserver* self,
    const KenoTarget* target);
KENO_C_API void keno_IntersectionObserver_unobserve(
    const KenoIntersectionObserver* self,
    const KenoTarget* target);
KENO_C_API void keno_IntersectionObserver_disconnect(
    const KenoIntersectionObserver* self);
KENO_C_API void keno_IntersectionObserver_takeRecords(
    const KenoIntersectionObserver* self,
    KenoIntersectionObserverEntrySink result);
KENO_C_API KenoIntersectionObserver* keno_IntersectionObserver_retain(
    const KenoIntersectionObserver* self);
KENO_C_API void keno_IntersectionObserver_release(
    KenoIntersectionObserver* self);

#ifdef __cplusplus
}  // extern "C"
#endif

#endif  // KENOCHROME_DLL_KENO_C_API_H_
