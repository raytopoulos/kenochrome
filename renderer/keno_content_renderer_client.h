// Copyright 2026 George Raftopoulos
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef KENOCHROME_RENDERER_KENO_CONTENT_RENDERER_CLIENT_H_
#define KENOCHROME_RENDERER_KENO_CONTENT_RENDERER_CLIENT_H_

#include "content/shell/renderer/shell_content_renderer_client.h"

namespace kenochrome {

// Renderer-process side of kenochrome. Reuses content_shell's renderer client
// and adds the observer that starts the program's kenoMain().
class KenoContentRendererClient : public content::ShellContentRendererClient {
 public:
  explicit KenoContentRendererClient(bool hide_until_ready);
  KenoContentRendererClient(const KenoContentRendererClient&) = delete;
  KenoContentRendererClient& operator=(const KenoContentRendererClient&) =
      delete;
  ~KenoContentRendererClient() override;

  // content::ContentRendererClient:
  void RenderFrameCreated(content::RenderFrame* render_frame) override;
  void RunScriptsAtDocumentStart(content::RenderFrame* render_frame) override;
  void RunScriptsAtDocumentEnd(content::RenderFrame* render_frame) override;

 private:
  const bool hide_until_ready_;
};

}  // namespace kenochrome

#endif  // KENOCHROME_RENDERER_KENO_CONTENT_RENDERER_CLIENT_H_
