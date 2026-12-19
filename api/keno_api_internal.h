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
// |owner| identifies the frame: the listeners, timers, observers and channels
// that kenoMain() and the functions it gives to the API create belong to it.
void RunMain(blink::WebLocalFrame* frame, const void* owner);

// Drops every function that belongs to |owner|, which frees the handles they
// captured. Called when the frame's page goes away.
void ReleasePage(const void* owner);

}  // namespace keno::internal

#endif  // KENOCHROME_API_KENO_API_INTERNAL_H_
