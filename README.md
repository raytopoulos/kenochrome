# kenochrome

Chromium's HTML and CSS engine, ripped out of Chromium and modified to be
driven from C/C++ instead of JavaScript.

Upstream project's web site is https://www.chromium.org

Right now kenochrome is a small shell on top of Chromium's content layer that
renders pages with JavaScript turned off. It reuses content_shell's window
for the time being.

## Building

You don't need a Chromium checkout or depot_tools. `bootstrap` downloads only
the parts of Chromium that kenochrome uses (pinned in `engine/manifest.json`)
plus the pinned build tools.

### Windows

Requirements:

- Git for Windows
- Visual Studio 2026 with **Desktop development with C++** and the
  **C++ ATL/MFC** components
- Windows SDK **10.0.28000** with **Debugging Tools for Windows**
  (10.0.26100.3323 or newer)
- About 20 GB of free disk space, preferably on an SSD (8.5 GB of sources
  and tools, 10.5 GB of build output)

Clone into `src\kenochrome` inside an empty folder of your choice. That folder
becomes the engine, and bootstrap fills in the rest of `src\` around the
repository:

```powershell
git clone https://github.com/raytopoulos/kenochrome kenochrome\src\kenochrome
cd kenochrome\src\kenochrome
.\bootstrap.ps1
.\build.ps1
```

Then run it:

```powershell
..\out\Default\kenochrome.exe test\nojs.html
```

### Linux

Not ready yet. `bootstrap.sh` and `build.sh` exist, but `engine/manifest.json`
must first be generated on Linux (see "Updating Chromium" below).

### Android

Builds only on Linux (WSL works), for now in a full Chromium checkout made with
depot_tools. Add `target_os = ['linux', 'android']` to its `.gclient`, run
`gclient sync`, and create `out/Android/args.gn`:

```
target_os = "android"
target_cpu = "arm64"          # "x64" for an emulator
is_debug = false
is_component_build = false
symbol_level = 0
root_extra_deps = [ "//kenochrome" ]
```

```
gn gen out/Android
autoninja -C out/Android kenochrome_apk
```

The app is `out/Android/apks/Kenochrome.apk`. The program is the same C++ code as
on other systems, with these differences:

- The pages are packed into the app. List them in `args.gn` with `keno_pages`,
  as paths below `keno_pages_dir`.
- `run()` never returns, because Android ends apps without telling them.
- `gpu = false` is ignored: Chromium can only draw with the GPU on Android.
- Give every page `<meta name="viewport" content="width=device-width">`. Without it,
  Chromium lays the page out for a desktop screen, and each click comes about
  0.3 seconds late, because the tap could be the start of a double-tap zoom.

### What bootstrap does

The repository has to sit inside the engine. Chromium's build tools cannot
read through junctions, and symlinks need admin rights on Windows:

```
kenochrome/                 the engine (any name)
  .tools/                   CIPD client (Chromium's package installer)
  src/                      the needed subset of Chromium
    kenochrome/             this repository
    out/Default/            build output
```

bootstrap refuses to run inside a full Chromium checkout made with gclient:
build there with `autoninja -C out/Default kenochrome` instead.

1. Downloads the pinned CIPD client and Python, both checked by hash.
2. Fetches the needed Chromium git repositories at the pinned commits, using a
   sparse partial clone: only the needed directories are downloaded and checked
   out.
3. Installs the pinned tools: gn, siso, clang, rust, node and others.
4. Puts in place the few files that Chromium's sync hooks normally generate
   (`engine/generated/`).
5. Applies kenochrome's fixes to Chromium (`engine/patches/`).
6. Generates the build with only kenochrome's graph loaded, so the rest of
   Chromium never needs to exist.

Running it again only does what changed. `build.ps1` runs gn and siso
directly, offline: no remote execution and no telemetry.

## Writing a program

Instead of JavaScript, a kenochrome program is C++ that uses the page's DOM
through `api/KenoApi.h`. The names follow the web API, so MDN's documentation
applies:

```cpp
#include "KenoApi.h"
using namespace keno;

int main(int argc, char** argv) {
  return run(argc, argv, {.page = "ui/index.html", .singleProcess = true});
}

void kenoMain(Document document) {
  Element list = document.getElementById("items");
  Element button = document.querySelector("button.add");
  button.addEventListener("click", [list](Event& event) {
    Element item = list.ownerDocument().createElement("li");
    item.append("Item ", std::to_string(list.childElementCount() + 1));
    if (event.as<MouseEvent>().shiftKey()) {
      item.classList().add("important");
    }
    list.append(item);
  });
}
```

`main()` is your program's own; `run()` opens the window and returns when it is
closed. Its options:

| Option | Default | What |
|---|---|---|
| `page` | the command line's | the HTML file, relative to the program's folder |
| `singleProcess` | `false` | `true`: everything runs in your program's process |
| `gpu` | `true` | `false`: draw on the CPU, which uses less memory |
| `hideUntilReady` | `true` | `false`: show the page while it loads, instead of when `kenoMain()` has finished |

In a single process, `kenoMain()` shares its memory with `main()`, but runs on
another thread. With several processes, Chromium starts your program again for
each of them, so `main()` should do nothing before `run()`, and `kenoMain()`
can't see `main()`'s data. A single process has no sandbox, and a crash anywhere
closes the program.

Pages can only use local files. `http`, `https` and every other network request
fails; a program that needs the network uses a library of its own.

Timers, animation frames and observers work as in JavaScript: `setTimeout`,
`requestAnimationFrame`, `new MutationObserver(...)` becomes
`MutationObserver observer(...)`. Form fields have their own classes:
`element.as<HTMLInputElement>().value()`.

A component is a template, a shadow tree and a style sheet:

```cpp
CSSStyleSheet theme("h3 { color: steelblue }");
ShadowRoot root = element.attachShadow();
root.setAdoptedStyleSheets({theme});
root.append(document.getElementById("card")
                .as<HTMLTemplateElement>().content().cloneNode(true));

element.animate({{{"opacity", "0"}}, {{"opacity", "1"}}}, {.duration = 300});
```

Where JavaScript returns a promise, the C++ API has an event
(`animation.addEventListener("finish", ...)`) or returns the value at once
(`navigator().clipboard().readText()`).

The DOM belongs to the main thread. Other threads send data to it through a
`Channel`, like a JavaScript worker's `postMessage()`:

```cpp
Channel<int> progress([bar](int percent) {  // runs on the main thread
  bar.style().setProperty("width", std::to_string(percent) + "%");
});
std::thread([progress] {                    // runs in its own thread
  for (int i = 0; i <= 100 && progress.postMessage(i); ++i) work();
}).detach();
```

kenoMain() runs on the page's main thread once the document is parsed (when
JavaScript's DOMContentLoaded would fire). How the JavaScript API maps to C++
(properties, null, lists, options, errors) is described at the top of
`KenoApi.h`; `FEATURE_CHECKLIST.md` lists which DOM features are supported.

### `<script>` tags

A program can run the page's `<script>` elements itself. It gives a function for
each kind, by file extension or `type` attribute, before `run()`:

```cpp
int main(int argc, char** argv) {
  scripts::handle(".py", [](const ScriptContext& script) {
    python.run(script.source(), script.document());
  });
  return run(argc, argv, {.page = "ui/index.html"});
}
```

```html
<p id="greeting"></p>
<script src="greet.py"></script>
```

What the function does is up to the program: run an interpreter, a bytecode, or
look up a C function by name. As in a browser, the script runs while the page is
parsed, when the elements below it don't exist yet; with `defer`, just before
`kenoMain()`. `KenoApi.h` has the details. Scripts have all the program's rights,
so only use files that you trust.

Refreshing the page runs the scripts and `kenoMain()` again, but the program
itself keeps running: unlike in JavaScript, its global variables keep their
values.

The program's files are set with `keno_program` in `args.gn`. The default is
the test program in `test/`, which handles five pages:

```powershell
..\out\Default\kenochrome.exe test\button.html
```
```powershell
..\out\Default\kenochrome.exe test\dom.html
```

```powershell
..\out\Default\kenochrome.exe test\window.html
```

```powershell
..\out\Default\kenochrome.exe test\rich.html
```

```powershell
..\out\Default\kenochrome.exe test\scripts.html
```

`test/dom.html` (the tree, classes and events), `test/window.html` (timers,
threads, forms, measuring and observers) and `test/rich.html` (components, style
sheets, animations, dialogs, drag and drop, clipboard and selection) check the
API and list the results, and so does `test/scripts.html` (`<script>` tags). The
window title shows how many passed.

The test program takes `--one-process` and `--cpu` before the page to try the
other launch modes. The pages can't tell whether the window really shows them,
so a script looks at the window itself in every mode, and checks that pages
can't reach the network (Windows only for now):

```powershell
py tools\check_window.py
```

## Using the DLL (Visual Studio)

`kenochrome.dll` is the engine as a library, so a program can be an ordinary
Visual Studio project with the same code as above. Build the DLL once:

```powershell
autoninja -C out/Default kenochrome_dll
```

(in a full Chromium checkout, from `src\`; with bootstrap's engine it is
`.\build.ps1 kenochrome_dll`). Then open
`examples/visual_studio/kenochrome.slnx` and run `hello`, or set up your own
x64 C++ project:

1. Add `dll/kenochrome.props` to it in **View > Other Windows > Property
   Manager**. It sets the include and library folders, C++20, and what Chromium
   needs from a program (an 8 MB stack and the application manifest).
2. `#include "KenoApi.h"`, and define `main()` and `kenoMain()`.

Debug and Release, and any recent Microsoft compiler, work with the same DLL.
C++ types can't cross between compilers, so the classes in `KenoApi.h` are
compiled into your program and call the DLL through plain C functions
(`dll/keno_c_api.h`), which other languages can use as well. Rebuild your program
when the DLL's API changes: `run()` refuses to start if the two differ.

Limits for now:

- Everything runs in your program's process (`singleProcess` is always `true`).
- The DLL needs the hundreds of other DLLs next to it in `out\Default`. Running
  from Visual Studio finds them there. To start the program outside of it, add
  `out\Default` to `PATH`.
- `kenochrome.props` copies Chromium's `icuuc.dll` next to your program. Without
  it, Windows finds its own `icuuc.dll` in `System32` first, and the program
  stops with "entry point not found".

`examples/visual_studio/dll_test` is the test program described above, using the
DLL. Give it a test page in **Debugging > Command Arguments**, and check its
window with:

```powershell
py tools\check_window.py --dll examples\visual_studio\dll_test\build\Release\dll_test.exe
```

After changing `KenoApi.h`, run `py tools\gen_c_api.py`. It writes the C function
and the inline code of each ordinary method, and stops with an error at one it
can't translate.

## Debugging

Pages have no JavaScript, but DevTools still works from a normal Chrome. It is
off unless you ask for it, because any program on the computer could use it to
control the page:

```powershell
kenochrome.exe --remote-debugging-port=9222 test\nojs.html
```

Open `chrome://inspect` in Chrome and click **inspect**.

## Repository layout

| Path | What |
|---|---|
| `api/KenoApi.h` | the C++ DOM API programs use |
| `app/`, `browser/`, `renderer/` | kenochrome's C++ code |
| `dll/` | `kenochrome.dll`'s C functions, and what programs need to use it |
| `examples/visual_studio/` | Visual Studio projects that use the DLL |
| `test/` | test pages and the test program |
| `BUILD.gn` | kenochrome's build targets |
| `engine/manifest.json` | pinned Chromium subset: repos, directories, tools |
| `engine/patches/` | kenochrome's changes to Chromium files |
| `engine/generated/` | files normally generated by Chromium's sync hooks |
| `engine/args.gn` | default build settings |
| `tools/bootstrap.py` | sets up the engine |
| `tools/build.py` | builds without depot_tools |
| `tools/check_window.py` | checks that the window shows the page |
| `tools/gen_c_api.py` | writes the repetitive part of `dll/` from `KenoApi.h` |
| `tools/export_manifest.py` | maintainers: regenerates `engine/` |

## Updating Chromium (maintainers)

This part needs a full Chromium checkout made with depot_tools:

1. Sync the full checkout to the new Chromium version, with this repository at
   `src/kenochrome` and `root_extra_deps = [ "//kenochrome" ]` in
   `out/Default/args.gn`.
2. Fix anything that broke, and build `kenochrome` there. Open the test pages
   and run `tools/check_window.py`.
3. Run:

   ```
   python3 tools/export_manifest.py --checkout <gclient root> --out-dir out/Default
   ```

   The exporter asks the build which files it actually read (inputs, the deps
   log, depfiles, `.proto` imports, and a few Python scripts traced while they
   run), adds every used project's license files, and turns any local changes
   to Chromium files into patches.
4. Commit `engine/`.

## License

kenochrome is under the BSD 3-Clause License: see [LICENSE](LICENSE). The parts
derived from Chromium (`app/keno_run.cc` and `engine/patches/`) also carry
Chromium's own BSD license, included in the same file.

The Chromium components that bootstrap downloads keep their own licenses. The
engine always includes each project's `README.chromium` and the license files
it names, so Chromium's `tools/licenses/licenses.py` can list them all. A built kenochrome
includes many third-party libraries, so binaries you distribute must ship their
notices too.
