// Copyright 2026 George Raftopoulos
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

// Glue between kenochrome's renderer code and the API implementation. Only
// public Blink types appear here, so it can be included anywhere.

#ifndef KENOCHROME_API_KENO_API_INTERNAL_H_
#define KENOCHROME_API_KENO_API_INTERNAL_H_

namespace blink {
class WebLocalFrame;
}

namespace keno::internal {

// Calls the program's kenoMain() with |frame|'s document. Main thread only.
// |owner| identifies the frame: event listeners added by kenoMain() and by
// the listeners it adds belong to it.
void RunMain(blink::WebLocalFrame* frame, const void* owner);

// Drops the callbacks of every event listener that belongs to |owner|, which
// frees the handles they captured. Called when the frame's page goes away.
void ReleaseListeners(const void* owner);

}  // namespace keno::internal

#endif  // KENOCHROME_API_KENO_API_INTERNAL_H_
