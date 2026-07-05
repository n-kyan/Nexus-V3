# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## What Nexus is

Nexus is the user's long-running personal project: a single centralized desktop app meant to eventually hold every tool, note, and utility they want on their Mac, organized however they like. Earlier iterations were a C++ terminal todo list and several Python attempts; this iteration exists because previous ones got tangled in frontend frameworks the user didn't have full control over. Dear ImGui was chosen deliberately for being fast, C++, and giving granular control without extra framework fluff. This is a personal/for-fun project, not a production app — the user sometimes wants to write pieces themselves (see "test_code" note below) rather than have Claude implement everything.

Three stated goals, roughly in order:

1. **Home screen** — a video-game-main-menu-style screen with a background image. **Done**: see Architecture below (`HomeModule`, `texture_loader`).
2. **Command line** — press `/` to open a bottom command bar, type `<command> <args>` and hit Enter to dispatch. **Done**: see "Command dispatch" below.
3. **Markdown note system** — a custom data structure for organizing notes (e.g. `/notes #school` to pull up notes tagged `#school`), plus a decision still pending on whether the editor itself is native or outsourced (e.g. Typora). **In progress** — the user is writing the notes data structure/logic themselves in a `test_code/` folder and will bring it back for review and help wiring it into the app. Don't implement notes logic preemptively; wait for them to ask.

## Build

```bash
# Configure (from repo root, first time only)
cmake -B build

# Build
cmake --build build

# Run
./build/Nexus
```

GLFW must be installed (e.g. `brew install glfw`). This project targets macOS only — it requires Metal, Cocoa, and QuartzCore frameworks.

`thirdparty/imgui` is a **git submodule** (tracking `https://github.com/ocornut/imgui.git`). After cloning, run `git submodule update --init` if it's empty. Do not `git add` files inside it directly or let it get re-added as a plain nested directory — it must stay a gitlink entry recorded in `.gitmodules`.

`build/`, `.DS_Store`, and `imgui.ini` are gitignored — never stage build artifacts or ImGui's runtime window-layout file.

## Architecture

Nexus is a macOS desktop application built with **Dear ImGui** rendered via **GLFW + Metal**.

- `src/main.mm` — GLFW/Metal/Cocoa boilerplate (window creation, render loop, Metal layer/drawable setup). The user wants this file kept as close to untouched boilerplate as possible — app-specific setup that needs Metal types (like loading the background texture) belongs in a separate `.mm` file (e.g. `app_bootstrap.mm`) called with a single line from `main.mm`, not inlined there.
- `src/app.h` / `app.cpp` — `AppState` (owns `CommandRegistry`, `ScreenManager`, command-bar text state) and `RunFrame()`, the per-frame entry point called from `main.mm`. Pure C++ — no Metal/Objective-C types allowed here, so it can compile as plain `.cpp`.
- `src/app_bootstrap.h` / `.mm` — the one `.mm` bridge file whose job is to construct `AppState` using Metal resources (currently: loading the background texture) that only `main.mm`'s `device` can produce. Keeps `main.mm` and `app.cpp` both clean of each other's concerns.
- `src/module.h` — `IModule` interface: `Name()`, `Draw()`, and `SetContext(const std::vector<std::string>& args)` (default no-op) for modules that need command args.
- `src/screen_manager.h` — `ScreenManager`: holds all modules, tracks the active one by name (`SetActive`), `GetActive()`, `DrawActive()`.
- `src/command_registry.h` — `CommandRegistry`: name → handler (`std::function<void(const std::vector<std::string>&)>`) map, `Execute(name, args)` returns false if unknown.
- `src/home_module.h` — `HomeModule : IModule`, the "home" screen. Fullscreen borderless window; draws the background image via `GetBackgroundDrawList()->AddImage()` scaled so **the image's height always matches the viewport height** and width follows proportionally (native aspect ratio never distorts) — width-only resizes crop/pillarbox instead of rescaling. Falls back to a flat dark fill if no texture loaded.
- `src/texture_loader.h` / `.mm` — loads an image file (currently `assets/backgrounds/option_2-9x.png`) via macOS's built-in **ImageIO/CoreGraphics** (deliberately *not* stb_image — this project is macOS-only already, so a first-party zero-dependency decoder was preferred over vendoring a new thirdparty header) and uploads it as a Metal `RGBA8` texture. Resolves the asset path relative to the **executable's location** (not the process's current working directory), so it loads correctly whether launched as `./build/Nexus` from the repo root or `./Nexus` from inside `build/`. Logs to stderr on load failure instead of failing silently.
- `assets/backgrounds/` — background art (low-res pixel-art style). `option_2-9x.png` is the current higher-resolution one in use; `option_1.png`/`option_2.png` are earlier lower-res alternates.
- `thirdparty/imgui/` — vendored Dear ImGui source (core + GLFW and Metal backends), as a git submodule.
- `CMakeLists.txt` — compiles ImGui core files, the GLFW+Metal backend, and all `src/*.cpp`/`*.mm` files into a single `Nexus` executable. ARC enabled for Objective-C++ via `-fobjc-arc`. Links `Metal`, `QuartzCore`, `Cocoa`, `ImageIO`, `CoreGraphics`.

The render loop wraps each frame in an `@autoreleasepool` to manage Metal/Objective-C object lifetimes. The Metal layer (`CAMetalLayer`) is attached directly to the GLFW window's `NSWindow` content view.

### Command dispatch convention

The `/`-key command bar (in `RunFrame`, `app.cpp`) tokenizes input by plain whitespace split (quoted-argument support intentionally deferred, not yet needed) and calls `registry.Execute(name, args)`. On an unknown command it shows `"That is not a command, press <enter> to clear"` in the bar; the next Enter press clears it.

Convention for wiring a screen module up to a command (decided deliberately over an alternative where a module's `Name()` implicitly doubled as its command name — rejected because it would force every command to be a screen name): each module gets one explicit line in `AppState`'s constructor via the `AppState::RegisterScreenCommand(name)` helper, which registers a command that does `screens.SetActive(name)` then forwards args to the module via `SetContext(args)`. This keeps `CommandRegistry` and `ScreenManager` decoupled and leaves room for future non-screen commands. `"home"` is registered this way already; a future `NotesModule` would add `RegisterScreenCommand("notes")` and implement `SetContext` to parse tags like `#school`.

## Language notes

Source files use `.mm` (Objective-C++) so they can mix standard C++17, Objective-C Metal API calls (`id<MTLDevice>`, `CAMetalLayer`, etc.), and ImGui C++ calls in the same file. New source files that need Metal or Cocoa APIs should also use `.mm`; pure C++ files can use `.cpp`.

## Development Instructions

1. Never implement any code outside of what was explicitly approved by me beforehand.
2. When asked how to implement a widget, layout, or tool:
  1. **Reference the Demo File First:** Always search `thirdparty/imgui/imgui_demo.cpp` for the relevant widget or feature requested (e.g., "ExampleAppConsole", "Tables", "Log"). 
  2. **Explain the Setup:** Point out the exact function or code block pattern used in `imgui_demo.cpp` so the user can cross-reference it.
  3. **Provide Clean, Isolated Code:** Extract the minimal immediate-mode C++ snippets required to achieve the requested layout. Do not provide massive walls of unrelated boilerplate.
3. Ensure all generated C++ code adheres strictly to the Dear ImGui paradigm:
  - **Immediate Mode Logic:** UI elements do not persist. They must sit cleanly within the main frame loop execution path.
  - **State-Binding Pointers:** Inputs that mutate data (e.g., `InputText`, `SliderInt`, `Checkbox`) must accept pointers to persistent or static state variables (e.g., `&my_variable`). Provide the accompanying variable declaration along with the widget.
  - **Strict Block Scoping:** Every `Begin...()` statement must have its matching `End...()` or `Pop...()` statement explicitly handled within the same scope to prevent rendering pipeline crashes.
4. Compilation & Build Context
  - The build system uses CMake (`CMakeLists.txt` is in the project root).
  - The main entry point is an Objective-C++ file (`src/main.mm`). If adding macOS-specific APIs or handling raw Metal textures, use `.mm` files. For decoupled backend logic, stick to standard `.cpp` and `.h` files.