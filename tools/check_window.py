#!/usr/bin/env python3
# Copyright 2026 George Raftopoulos
# Use of this source code is governed by a BSD-style license that can be
# found in the LICENSE file.

"""Checks that kenochrome's windows really show the page, in every launch mode.

The test pages can't notice a blank window: they pass as long as the page works,
even if none of it reaches the screen. This opens test/button.html in each mode
and looks for the button's color in a picture of the window. It also opens a
page full of http:// links to a small local server, which must not be contacted.

Run it after updating Chromium, with the test program built:

  py tools/check_window.py [path to kenochrome.exe]

Or check kenochrome.dll, with the dll_test program built in Visual Studio:

  py tools/check_window.py --dll examples/visual_studio/dll_test/build/Release/dll_test.exe

Windows only for now. Windows open and close by themselves; leave them alone
while it runs. Exits with 1 if anything failed.
"""

import ctypes
import ctypes.wintypes as wt
import os
import pathlib
import socket
import subprocess
import sys
import tempfile
import threading
import time

REPO = pathlib.Path(__file__).resolve().parent.parent
MODES = {
    'several processes, GPU': [],
    'several processes, CPU': ['--cpu'],
    'one process, GPU': ['--one-process'],
    'one process, CPU': ['--one-process', '--cpu'],
}
TOMATO = bytes((71, 99, 255))  # The button's color, as blue, green, red.
MIN_PIXELS = 2000
TIMEOUT = 15  # Seconds for a window to show the page.
SETTLE = 2  # Seconds in which a page could still contact the server.


class BitmapInfo(ctypes.Structure):
    _fields_ = [
        ('size', wt.DWORD), ('width', wt.LONG), ('height', wt.LONG),
        ('planes', wt.WORD), ('bits', wt.WORD), ('compression', wt.DWORD),
        ('image_size', wt.DWORD), ('x_ppm', wt.LONG), ('y_ppm', wt.LONG),
        ('used', wt.DWORD), ('important', wt.DWORD), ('colors', wt.DWORD * 3),
    ]


def load_windows_api():
    user32 = ctypes.WinDLL('user32')
    gdi32 = ctypes.WinDLL('gdi32')
    # Handles are 64-bit; ctypes assumes int unless told otherwise.
    for function, result, arguments in [
        (user32.GetDC, wt.HDC, [wt.HWND]),
        (user32.ReleaseDC, ctypes.c_int, [wt.HWND, wt.HDC]),
        (user32.PrintWindow, wt.BOOL, [wt.HWND, wt.HDC, wt.UINT]),
        (user32.PostMessageW, wt.BOOL,
         [wt.HWND, wt.UINT, wt.WPARAM, wt.LPARAM]),
        (gdi32.CreateCompatibleDC, wt.HDC, [wt.HDC]),
        (gdi32.CreateCompatibleBitmap, wt.HBITMAP,
         [wt.HDC, ctypes.c_int, ctypes.c_int]),
        (gdi32.SelectObject, wt.HGDIOBJ, [wt.HDC, wt.HGDIOBJ]),
        (gdi32.GetDIBits, ctypes.c_int,
         [wt.HDC, wt.HBITMAP, wt.UINT, wt.UINT, ctypes.c_void_p,
          ctypes.c_void_p, wt.UINT]),
        (gdi32.DeleteObject, wt.BOOL, [wt.HGDIOBJ]),
        (gdi32.DeleteDC, wt.BOOL, [wt.HDC]),
    ]:
        function.restype = result
        function.argtypes = arguments
    user32.SetProcessDPIAware()
    return user32, gdi32


if sys.platform == 'win32':
    USER32, GDI32 = load_windows_api()


def find_window(pid):
    """The visible top-level window of process |pid| that has a title."""
    found = []

    @ctypes.WINFUNCTYPE(wt.BOOL, wt.HWND, wt.LPARAM)
    def visit(window, _):
        owner = wt.DWORD()
        USER32.GetWindowThreadProcessId(wt.HWND(window), ctypes.byref(owner))
        if (owner.value == pid and USER32.IsWindowVisible(wt.HWND(window)) and
            USER32.GetWindowTextLengthW(wt.HWND(window))):
            found.append(window)
        return True

    USER32.EnumWindows(visit, 0)
    return found[0] if found else None


def count_tomato(window):
    """Number of tomato pixels in what |window| shows on the screen."""
    rect = wt.RECT()
    USER32.GetWindowRect(wt.HWND(window), ctypes.byref(rect))
    width, height = rect.right - rect.left, rect.bottom - rect.top
    if width <= 0 or height <= 0:
        return 0
    screen = USER32.GetDC(None)
    memory = GDI32.CreateCompatibleDC(screen)
    bitmap = GDI32.CreateCompatibleBitmap(screen, width, height)
    previous = GDI32.SelectObject(memory, bitmap)
    PW_RENDERFULLCONTENT = 2  # Include what the GPU drew.
    USER32.PrintWindow(window, memory, PW_RENDERFULLCONTENT)
    GDI32.SelectObject(memory, previous)
    info = BitmapInfo(size=40, width=width, height=-height, planes=1, bits=32)
    pixels = ctypes.create_string_buffer(width * height * 4)
    GDI32.GetDIBits(memory, bitmap, 0, height, pixels, ctypes.byref(info), 0)
    GDI32.DeleteObject(bitmap)
    GDI32.DeleteDC(memory)
    USER32.ReleaseDC(None, screen)
    data = pixels.raw
    return sum(1 for i in range(0, len(data), 4) if data[i:i + 3] == TOMATO)


class Server:
    """Counts connections, the way a web server would receive them."""

    def __init__(self):
        self.connections = 0
        self.socket = socket.create_server(('127.0.0.1', 0))
        self.url = 'http://127.0.0.1:%d' % self.socket.getsockname()[1]
        threading.Thread(target=self.serve, daemon=True).start()

    def serve(self):
        while True:
            connection, _ = self.socket.accept()
            self.connections += 1
            connection.close()


def network_page(url):
    """Every way for a page without JavaScript to reach the network."""
    return f'''<!DOCTYPE html><title>network test</title>
<link rel="preconnect" href="{url}">
<link rel="stylesheet" href="{url}/style.css">
<style>@font-face {{ font-family: f; src: url({url}/font.woff) }}
p {{ font-family: f; background: url({url}/background.png) }}</style>
<p>Text</p><img src="{url}/image.png"><iframe src="{url}/frame"></iframe>
<div style="background: tomato; width: 300px; height: 100px"></div>'''


def check(exe, page, switches, env, settle=0):
    """Opens |page| and returns what went wrong, or None."""
    with tempfile.TemporaryDirectory(ignore_cleanup_errors=True) as profile:
        process = subprocess.Popen(
            # Chromium doesn't draw pages in windows that others cover.
            [exe, '--disable-backgrounding-occluded-windows',
             f'--user-data-dir={profile}', *switches, page],
            env=env, stderr=subprocess.DEVNULL)
        try:
            window, pixels = None, 0
            deadline = time.monotonic() + TIMEOUT
            while pixels < MIN_PIXELS:
                if process.poll() is not None:
                    return f'exited with code {process.returncode:#x}'
                if time.monotonic() > deadline:
                    return ('the window is blank or the page did not load'
                            if window else 'no window appeared')
                window = find_window(process.pid)
                if window:
                    pixels = count_tomato(window)
                time.sleep(0.2)
            time.sleep(settle)
            WM_CLOSE = 0x10
            USER32.PostMessageW(window, WM_CLOSE, 0, 0)
            try:
                code = process.wait(10)
            except subprocess.TimeoutExpired:
                return 'did not close'
            return f'exited with code {code:#x}' if code else None
        finally:
            if process.poll() is None:
                process.kill()
                process.wait()


def main():
    if sys.platform != 'win32':
        sys.exit('check_window.py only works on Windows for now.')
    out_dir = REPO.parent / 'out' / 'Default'
    arguments = sys.argv[1:]
    modes, env = MODES, None
    if arguments[:1] == ['--dll']:
        arguments = arguments[1:]
        if not arguments:
            sys.exit(__doc__)
        # The DLL only works in one process. Let the program find it.
        modes = {m: s for m, s in MODES.items() if m.startswith('one process')}
        env = dict(os.environ, PATH=f'{out_dir};{os.environ["PATH"]}')
    exe = os.path.abspath(arguments[0] if arguments else
                          out_dir / 'kenochrome.exe')
    failed = 0

    def report(name, problem):
        nonlocal failed
        failed += problem is not None
        print(f'FAIL  {name}: {problem}' if problem else f'ok    {name}',
              flush=True)

    for mode, switches in modes.items():
        report(f'shows the page ({mode})',
               check(exe, str(REPO / 'test' / 'button.html'), switches, env))

    for mode in modes:
        if 'GPU' not in mode:
            continue
        server = Server()
        with tempfile.TemporaryDirectory() as folder:
            page = pathlib.Path(folder) / 'network.html'
            page.write_text(network_page(server.url), encoding='utf-8')
            problem = check(exe, str(page), modes[mode], env, settle=SETTLE)
        if not problem and server.connections:
            problem = f'the page made {server.connections} connections'
        report(f'stays off the network ({mode})', problem)

    print(f'{failed} failed' if failed else 'all passed')
    sys.exit(1 if failed else 0)


if __name__ == '__main__':
    main()
