// Copyright 2026 George Raftopoulos
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef KENOCHROME_BROWSER_KENO_BLOCKED_URL_LOADER_FACTORY_H_
#define KENOCHROME_BROWSER_KENO_BLOCKED_URL_LOADER_FACTORY_H_

#include "base/memory/self_deleting.h"
#include "mojo/public/cpp/bindings/pending_receiver.h"
#include "mojo/public/cpp/bindings/pending_remote.h"
#include "services/network/public/cpp/self_deleting_url_loader_factory.h"
#include "services/network/public/mojom/url_loader_factory.mojom.h"

namespace kenochrome {

// Stands in for Chromium's network: every request fails with
// net::ERR_BLOCKED_BY_CLIENT. Deletes itself when nobody uses it anymore.
class KenoBlockedURLLoaderFactory final
    : public network::SelfDeletingURLLoaderFactory {
 public:
  KenoBlockedURLLoaderFactory(
      mojo::PendingReceiver<network::mojom::URLLoaderFactory> receiver,
      base::SelfDeletingPassKey key);
  KenoBlockedURLLoaderFactory(const KenoBlockedURLLoaderFactory&) = delete;
  KenoBlockedURLLoaderFactory& operator=(const KenoBlockedURLLoaderFactory&) =
      delete;

 private:
  ~KenoBlockedURLLoaderFactory() override;

  // network::mojom::URLLoaderFactory:
  void CreateLoaderAndStart(
      mojo::PendingReceiver<network::mojom::URLLoader> receiver,
      int32_t request_id,
      uint32_t options,
      const network::ResourceRequest& request,
      mojo::PendingRemote<network::mojom::URLLoaderClient> client,
      const net::MutableNetworkTrafficAnnotationTag& traffic_annotation)
      override;
};

}  // namespace kenochrome

#endif  // KENOCHROME_BROWSER_KENO_BLOCKED_URL_LOADER_FACTORY_H_
