// Copyright 2026 George Raftopoulos
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "kenochrome/renderer/keno_content_renderer_client.h"

#include "kenochrome/renderer/keno_frame_observer.h"

namespace kenochrome {

KenoContentRendererClient::KenoContentRendererClient()
    : content::ShellContentRendererClient(/*is_browsertest=*/false) {}

KenoContentRendererClient::~KenoContentRendererClient() = default;

void KenoContentRendererClient::RenderFrameCreated(
    content::RenderFrame* render_frame) {
  content::ShellContentRendererClient::RenderFrameCreated(render_frame);
  // Deletes itself when the frame goes away.
  new KenoFrameObserver(render_frame);
}

}  // namespace kenochrome
