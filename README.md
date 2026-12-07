# Nox Engine (`mini6410` branch)

A lightweight, Entity-Component-System (ECS) based 2D game engine built with C++ and SDL2.

Nox Engine is designed to be modular and easy to drop into projects as a Git submodule, compiling into a static library (`libnox_engine.a`). This `mini6410` branch is adapted for embedded Linux targets (FriendlyARM Mini6410, `480x272` framebuffer/DirectFB) using software `SDL_Surface` blitting and GPIO button input.

## ✨ Features
* **Core ECS Architecture:** Entity-Component-System (`Manager`, `Entity`, `Component`) with bitset component lookup and entity grouping.
* **Scene Management:** Layered scene system (`Scene`, `SceneManager`) supporting overlay panels and input locking.
* **Software Surface Rendering:** `RGB565` `SDL_Surface` loading with magenta (`0xFF00FF`) colorkeying and `SDL_BlitSurface` / `SDL_BlitScaled` drawing.
* **Pre-Rotated State-Machine Animator:** `Animator` slices sprite sheets into 4 pre-computed cardinal orientations (`0°`, `90°`, `180°`, `270°`) and transitions across conditional edges.
* **Collision Detection:** AABB collision detection (`Collider`) with trigger volumes, static flags, and velocity-offset lookahead.
* **Input Handling:** Non-blocking `/dev/buttons` GPIO controller (`Controller`) and `MouseTracker` component. *(UI button/text/counter components and `SDL_ttf`/`SDL_mixer` are disabled on this branch.)*

## 🛠️ Prerequisites
To build the engine, you need `g++` (supporting `-std=c++0x`), `make`, `ar`, and the SDL2 + SDL2_image development libraries.

**Ubuntu/Debian:**
```bash
sudo apt-get install g++ make libsdl2-dev libsdl2-image-dev
```
**macOS (Homebrew):**
```bash
brew install sdl2 sdl2_image
```

## 🏗️ Building the Engine
The Engine is typically built automatically by the parent project's Makefile, but you can build it standalone to generate the static library:

```bash
# Clone the repository
git clone -b mini6410 https://github.com/noxayyyy/nox-engine.git
cd nox-engine

# Compile the static library (libnox_engine.a)
make

# Clean build files
make clean
```

## 📚 Documentation
The engine uses Doxygen for automated documentation.

**[View the Live API Documentation (`main` branch)](https://noxayyyy.github.io/nox-engine/)**

To generate the documentation locally:
1. Ensure Doxygen and Graphviz are installed.
2. Run `doxygen Doxyfile` in the `engine/` directory.
3. Open `docs/html/index.html` in your web browser.
