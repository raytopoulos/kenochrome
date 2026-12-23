// Copyright 2026 George Raftopoulos
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "kenochrome/renderer/keno_frame_observer.h"

#include "content/public/renderer/render_frame.h"
#include "kenochrome/api/keno_api_internal.h"

namespace kenochrome {

KenoFrameObserver::KenoFrameObserver(content::RenderFrame* render_frame)
    : content::RenderFrameObserver(render_frame),
      content::RenderFrameObserverTracker<KenoFrameObserver>(render_frame) {}

KenoFrameObserver::~KenoFrameObserver() = default;

void KenoFrameObserver::BeginPage(bool hide_until_ready) {
  if (render_frame()->IsMainFrame()) {
    keno::internal::BeginPage(render_frame()->GetWebFrame(), this,
                              hide_until_ready);
  }
}

void KenoFrameObserver::RunProgram() {
  // Frames inside the page (iframes) don't run kenoMain() for now.
  if (!render_frame()->IsMainFrame()) {
    return;
  }
  keno::internal::RunMain(render_frame()->GetWebFrame(), this);
}

void KenoFrameObserver::DidCommitProvisionalLoad(
    ui::PageTransition transition) {
  // A new document replaced the old one: the old page's functions go.
  keno::internal::ReleasePage(this);
}

void KenoFrameObserver::OnDestruct() {
  keno::internal::ReleasePage(this);
  delete this;
}

}  // namespace kenochrome
