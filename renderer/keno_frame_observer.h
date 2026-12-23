// Copyright 2026 George Raftopoulos
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef KENOCHROME_RENDERER_KENO_FRAME_OBSERVER_H_
#define KENOCHROME_RENDERER_KENO_FRAME_OBSERVER_H_

#include "content/public/renderer/render_frame_observer.h"
#include "content/public/renderer/render_frame_observer_tracker.h"

namespace kenochrome {

// Watches one frame and runs the program's kenoMain() each time a document
// finishes parsing in the main frame (JavaScript's DOMContentLoaded).
class KenoFrameObserver
    : public content::RenderFrameObserver,
      public content::RenderFrameObserverTracker<KenoFrameObserver> {
 public:
  explicit KenoFrameObserver(content::RenderFrame* render_frame);
  KenoFrameObserver(const KenoFrameObserver&) = delete;
  KenoFrameObserver& operator=(const KenoFrameObserver&) = delete;
  ~KenoFrameObserver() override;

  // Prepares for the new document's scripts, if this is the main frame.
  void BeginPage(bool hide_until_ready);

  // Runs kenoMain(), if this is the main frame.
  void RunProgram();

  // content::RenderFrameObserver:
  void DidCommitProvisionalLoad(ui::PageTransition transition) override;
  void OnDestruct() override;
};

}  // namespace kenochrome

#endif  // KENOCHROME_RENDERER_KENO_FRAME_OBSERVER_H_
