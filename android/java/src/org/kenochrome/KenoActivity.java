// Copyright 2026 George Raftopoulos
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

package org.kenochrome;

import android.app.Activity;
import android.content.Intent;
import android.graphics.Insets;
import android.net.Uri;
import android.os.Build;
import android.os.Bundle;
import android.view.KeyEvent;
import android.view.WindowInsets;

import org.chromium.base.CommandLine;
import org.chromium.base.Log;
import org.chromium.base.library_loader.LibraryLoader;
import org.chromium.base.library_loader.LibraryProcessType;
import org.chromium.content_public.browser.BrowserStartupController;
import org.chromium.content_public.browser.BrowserStartupController.StartupMetrics;
import org.chromium.content_public.browser.DeviceUtils;
import org.chromium.content_public.browser.Visibility;
import org.chromium.content_public.browser.WebContents;
import org.chromium.content_shell.Shell;
import org.chromium.content_shell.ShellManager;
import org.chromium.ui.base.ActivityWindowAndroid;
import org.chromium.ui.base.IntentRequestTracker;

import java.io.File;
import java.io.IOException;

/**
 * The app's window. It starts the engine and opens the program's page. Reuses content_shell's
 * views for the time being.
 */
public class KenoActivity extends Activity {
    private static final String TAG = "kenochrome";

    /**
     * For developers: switches and arguments for main(), e.g. adb shell am start -n
     * org.kenochrome.app/org.kenochrome.KenoActivity --esa commandLineArgs test/dom.html
     */
    private static final String COMMAND_LINE_ARGS_KEY = "commandLineArgs";

    private static final String COMMAND_LINE_FILE = "/data/local/tmp/kenochrome-command-line";

    // Set by keno_run_android.cc, from the program's LaunchOptions.
    private static final String PAGE_SWITCH = "keno-page";
    private static final String SINGLE_PROCESS_SWITCH = "single-process";

    private ShellManager mShellManager;
    private ActivityWindowAndroid mWindow;
    private IntentRequestTracker mIntentRequestTracker;

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);

        if (!CommandLine.isInitialized()) {
            CommandLine.initFromFile(COMMAND_LINE_FILE);
            String[] arguments = getIntent().getStringArrayExtra(COMMAND_LINE_ARGS_KEY);
            if (arguments != null) {
                CommandLine.getInstance().appendSwitchesAndArguments(arguments);
            }
        }
        DeviceUtils.updateDeviceSpecificUserAgentSwitch(this);

        // Runs the program's main() until it calls keno::run().
        LibraryLoader.getInstance().ensureInitialized();

        mShellManager = new ShellManager(this, null);
        setContentView(mShellManager);
        keepClearOfSystemBars();
        mIntentRequestTracker = IntentRequestTracker.createFromActivity(this);
        mWindow =
                new ActivityWindowAndroid(
                        this,
                        /* listenToActivityState= */ true,
                        mIntentRequestTracker,
                        /* insetObserver= */ null,
                        /* occlusionTrackingAllowed= */ true);
        mIntentRequestTracker.restoreInstanceState(savedInstanceState);
        mShellManager.setWindow(mWindow);
        mWindow.setAnimationPlaceholderView(
                mShellManager.getContentViewRenderView().getSurfaceView());

        boolean singleProcess = CommandLine.getInstance().hasSwitch(SINGLE_PROCESS_SWITCH);
        BrowserStartupController.getInstance()
                .startBrowserProcessesAsync(
                        LibraryProcessType.PROCESS_BROWSER,
                        /* startGpuProcess= */ !singleProcess,
                        /* startMinimalBrowser= */ false,
                        singleProcess,
                        new BrowserStartupController.StartupCallback() {
                            @Override
                            public void onSuccess(StartupMetrics metrics) {
                                if (!isDestroyed()) openPage();
                            }

                            @Override
                            public void onFailure() {
                                Log.e(TAG, "The engine didn't start.");
                                finish();
                            }
                        });
    }

    private void openPage() {
        String page = CommandLine.getInstance().getSwitchValue(PAGE_SWITCH);
        if (page == null || page.isEmpty()) {
            mShellManager.launchShell("about:blank");
            return;
        }
        try {
            File folder = KenoPages.install(this);
            File file = page.startsWith("/") ? new File(page) : new File(folder, page);
            mShellManager.launchShell(Uri.fromFile(file).toString());
        } catch (IOException e) {
            Log.e(TAG, "Can't copy the app's pages", e);
            finish();
        }
    }

    // Since Android 15, apps are drawn behind the status bar, the navigation bar and the keyboard.
    private void keepClearOfSystemBars() {
        if (Build.VERSION.SDK_INT < Build.VERSION_CODES.R) return;
        getWindow().setDecorFitsSystemWindows(false);
        mShellManager.setOnApplyWindowInsetsListener(
                (view, windowInsets) -> {
                    Insets insets =
                            windowInsets.getInsets(
                                    WindowInsets.Type.systemBars()
                                            | WindowInsets.Type.displayCutout()
                                            | WindowInsets.Type.ime());
                    view.setPadding(insets.left, insets.top, insets.right, insets.bottom);
                    return WindowInsets.CONSUMED;
                });
    }

    private WebContents getWebContents() {
        Shell shell = mShellManager != null ? mShellManager.getActiveShell() : null;
        return shell != null ? shell.getWebContents() : null;
    }

    @Override
    public boolean onKeyUp(int keyCode, KeyEvent event) {
        WebContents webContents = getWebContents();
        if (keyCode == KeyEvent.KEYCODE_BACK
                && webContents != null
                && webContents.getNavigationController().canGoBack()) {
            webContents.getNavigationController().goBack();
            return true;
        }
        return super.onKeyUp(keyCode, event);
    }

    @Override
    protected void onSaveInstanceState(Bundle outState) {
        super.onSaveInstanceState(outState);
        mIntentRequestTracker.saveInstanceState(outState);
    }

    @Override
    protected void onStart() {
        super.onStart();
        WebContents webContents = getWebContents();
        if (webContents != null) webContents.updateWebContentsVisibility(Visibility.VISIBLE);
    }

    @Override
    protected void onStop() {
        super.onStop();
        WebContents webContents = getWebContents();
        if (webContents != null) webContents.updateWebContentsVisibility(Visibility.HIDDEN);
    }

    @Override
    public void onActivityResult(int requestCode, int resultCode, Intent data) {
        super.onActivityResult(requestCode, resultCode, data);
        mIntentRequestTracker.onActivityResult(requestCode, resultCode, data);
    }

    @Override
    protected void onDestroy() {
        if (mShellManager != null) {
            Shell shell = mShellManager.getActiveShell();
            if (shell != null) shell.close();
            mShellManager.destroy();
        }
        if (mWindow != null) mWindow.destroy();
        super.onDestroy();
    }
}
