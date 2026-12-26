// Copyright 2026 George Raftopoulos
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

package org.kenochrome;

import android.content.Context;
import android.content.pm.PackageManager;

import org.chromium.base.FileUtils;
import org.chromium.base.PathUtils;

import java.io.File;
import java.io.IOException;
import java.nio.charset.StandardCharsets;
import java.nio.file.Files;
import java.util.Arrays;
import java.util.zip.ZipEntry;
import java.util.zip.ZipInputStream;

/**
 * The program's pages. They are packed into the app, and copied to normal files when the app was
 * installed or updated, so that file: links between them work and C++ can open them.
 */
final class KenoPages {
    // Made by keno_pages_zip in BUILD.gn.
    private static final String ZIP = "pages.zip";
    private static final String FOLDER = "pages";
    private static final String STAMP = "pages.installed";

    private KenoPages() {}

    /** Returns the folder with the pages. */
    static File install(Context context) throws IOException {
        File data = new File(PathUtils.getDataDirectory());
        File folder = new File(data, FOLDER);
        File stamp = new File(data, STAMP);
        byte[] version = installTime(context).getBytes(StandardCharsets.UTF_8);
        if (stamp.exists()
                && Arrays.equals(Files.readAllBytes(stamp.toPath()), version)) {
            return folder;
        }
        stamp.delete();
        if (folder.exists() && !FileUtils.recursivelyDeleteFile(folder, FileUtils.DELETE_ALL)) {
            throw new IOException("Can't delete the old pages in " + folder);
        }
        unpack(context, folder);
        // Last, so that an interrupted copy starts again.
        Files.write(stamp.toPath(), version);
        return folder;
    }

    private static void unpack(Context context, File folder) throws IOException {
        try (ZipInputStream zip = new ZipInputStream(context.getAssets().open(ZIP))) {
            ZipEntry entry;
            while ((entry = zip.getNextEntry()) != null) {
                File file = new File(folder, entry.getName());
                Files.createDirectories(file.getParentFile().toPath());
                Files.copy(zip, file.toPath());
            }
        }
    }

    private static String installTime(Context context) {
        try {
            return Long.toString(
                    context.getPackageManager()
                            .getPackageInfo(context.getPackageName(), 0)
                            .lastUpdateTime);
        } catch (PackageManager.NameNotFoundException e) {
            throw new IllegalStateException(e);
        }
    }
}
