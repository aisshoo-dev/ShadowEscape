# Shadow Escape — C++ / SFML 3

A black-and-white 2D platformer demonstrating Object-Oriented Programming with SFML 3.

## Controls

| Key | Action |
|-----|--------|
| A / ← | Move left |
| D / → | Move right |
| W / ↑ / Space | Jump |
| Q / Shift | Toggle Shadow Mode |
| Escape | Quit |

## OOP Concepts

| Concept | Where |
|---------|-------|
| **Abstract class** | `Entity` — pure-virtual `update()` and `draw()` |
| **Inheritance** | `Player`, `Enemy`, `Collectible` all extend `Entity` |
| **Polymorphism** | `Level::draw()` calls `entity.draw()` virtually for all types |
| **Encapsulation** | Private members with public getters/setters in all classes |
| **Constructors** | Every class has parameterised constructors |
| **Composition** | `Level` owns `Platform`, `Enemy`, `Collectible` vectors |

## File Structure

```
shadow-escape-cpp/
├── main.cpp          Entry point
├── Entity.h/cpp      Abstract base class
├── Platform.h/cpp    Solid platforms + shadow barriers
├── Collectible.h/cpp Spinning gem pick-ups
├── Enemy.h/cpp       5 enemy types (Spiker, Bouncer, Flyer, Shooter, Speeder)
├── Player.h/cpp      Player character with shadow mode
├── Level.h/cpp       5 level definitions + object management
├── Game.h/cpp        Main loop, events, collision, HUD
├── CMakeLists.txt    CMake build file
└── README.md
```

## Build Instructions

### Requirements
- **SFML 3.x** — https://www.sfml-dev.org/
- **CMake 3.16+**
- **C++17 compiler** (GCC 10+, Clang 11+, MSVC 2019+)

---

### Windows (MSYS2 — recommended)

1. Install [MSYS2](https://www.msys2.org/), open **MSYS2 MinGW64** shell.
2. Install dependencies:
   ```bash
   pacman -Syu
   pacman -S mingw-w64-x86_64-gcc mingw-w64-x86_64-cmake mingw-w64-x86_64-sfml
   ```
3. Build:
   ```bash
   cd /path/to/shadow-escape-cpp
   cmake -B build -G "MinGW Makefiles"
   cmake --build build
   ./build/ShadowEscape.exe
   ```

### Windows (Visual Studio)

1. Install [SFML 3](https://www.sfml-dev.org/download/) and [CMake](https://cmake.org/).
2. Set `SFML_DIR` to your SFML cmake directory, e.g.:
   ```
   cmake -B build -DSFML_DIR="C:/SFML-3/lib/cmake/SFML"
   cmake --build build --config Release
   ```

### Linux (Ubuntu / Debian)

```bash
sudo apt install cmake g++ libsfml-dev   # may be SFML 2 — see note below
cd shadow-escape-cpp
cmake -B build && cmake --build build
./build/ShadowEscape
```

> **Note:** `apt` often provides SFML 2. To use SFML 3, build it from source:
> ```bash
> git clone https://github.com/SFML/SFML.git && cd SFML
> cmake -B build -DCMAKE_BUILD_TYPE=Release && cmake --build build
> sudo cmake --install build
> ```

### macOS (Homebrew)

```bash
brew install sfml cmake
cd shadow-escape-cpp
cmake -B build && cmake --build build
./build/ShadowEscape
```

---

## Game Overview

| Level | Name | Enemies | Special |
|-------|------|---------|---------|
| 1 | The Awakening | 3 Spikers | — |
| 2 | Bounce Chamber | 2 Bouncers | — |
| 3 | Aerial Assault | 3 Flyers | — |
| 4 | Shadow Gate | 2 Shooters + 2 Speeders | Shadow barrier wall |
| 5 | Final Chaos | All 5 types | Shadow barrier wall |

**Shadow Mode** (Q/Shift): lets the player phase through the dashed white barrier walls.  
Lasts **5 seconds**, cooldown **7 seconds**. Bar shown at the bottom of the screen.
