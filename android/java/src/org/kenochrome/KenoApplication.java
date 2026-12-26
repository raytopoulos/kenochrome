// Copyright 2026 George Raftopoulos
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

package org.kenochrome;

import android.app.Application;
import android.content.Context;

import org.chromium.base.ApplicationStatus;
import org.chromium.base.ContextUtils;
import org.chromium.base.PathUtils;
import org.chromium.base.library_loader.LibraryLoader;
import org.chromium.base.library_loader.LibraryProcessType;
import org.chromium.net.NetworkChangeNotifier;

/** Prepares every process of the app. */
public class KenoApplication extends Application {
    @Override
    protected void attachBaseContext(Context base) {
        super.attachBaseContext(base);
        ContextUtils.initApplicationContext(this);
        LibraryLoader.getInstance()
                .setLibraryProcessType(
                        isMainProcess()
                                ? LibraryProcessType.PROCESS_BROWSER
                                : LibraryProcessType.PROCESS_CHILD);
        if (isMainProcess()) {
            PathUtils.setPrivateDataDirectorySuffix("kenochrome");
            ApplicationStatus.initialize(this);
        }
    }

    @Override
    public void onCreate() {
        super.onCreate();
        if (isMainProcess()) {
            // The engine expects it, though pages can't use the network.
            NetworkChangeNotifier.init();
        }
    }

    // The names of Chromium's other processes have a colon.
    private static boolean isMainProcess() {
        return !ContextUtils.getProcessName().contains(":");
    }
}
