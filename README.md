<div align="center">

# OpenGL 3D Solar System Simulation (C++17 / FreeGLUT)

**Interactive 3D Solar System simulation in C++17 and OpenGL/FreeGLUT — featuring a decoupled OpenGL-free core (`SolarSystemSimulation` + hardened RAII BMP parser), delta-time orbital mechanics, UV-mapped textures, Saturn's rings, Earth's Moon, a 2,000-star skybox, responsive 2D telemetry HUD, and CTest + ASan/UBSan verification.**

[![CI](https://img.shields.io/github/actions/workflow/status/Elton1466/opengl-solar-system-sim/ci.yml?style=flat-square&label=CI)](https://github.com/Elton1466/opengl-solar-system-sim/actions)
[![C++17](https://img.shields.io/badge/C%2B%2B-17_%2B_ASan%2FUBSan-00599C?style=flat-square&logo=cplusplus&logoColor=white)](https://isocpp.org/)
[![OpenGL](https://img.shields.io/badge/OpenGL-FreeGLUT-5586A4?style=flat-square&logo=opengl&logoColor=white)](https://www.opengl.org/)
[![Docker](https://img.shields.io/badge/Docker-Multi--Stage_Non--Root-2496ED?style=flat-square&logo=docker&logoColor=white)](#docker)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg?style=flat-square)](LICENSE)

> [🇧🇷 Leia a documentação em Português (PT-BR)](README.pt-BR.md)

</div>

---

## 1. Project Overview

`opengl-solar-system-sim` is a modular C++17 + OpenGL/FreeGLUT 3D Solar System simulation modeling the Sun, all 8 planets, Earth's Moon, Saturn's tilted ring system, and a 2,000-star spherical skybox. The project separates pure simulation math and binary BMP decoding (`solar_core`) from OpenGL/FreeGLUT rendering so core logic and all 11 planetary textures are verified automatically via CTest and AddressSanitizer/UBSan in headless CI.

### Visual Preview

![OpenGL 3D Solar System overview showing the Sun, orbital ellipses, planets, 2,000-star skybox, and live 2D telemetry HUD](docs/images/solar-system-overview.png)

| Saturn & Tilted Rings Close-Up (`6`) | Earth & Moon Close-Up (`3`) |
| :---: | :---: |
| ![Saturn and tilted textured rings close-up with telemetry HUD](docs/images/saturn-rings-closeup.png) | ![Earth and Moon orbital close-up with telemetry HUD](docs/images/earth-moon-closeup.png) |

## 2. Problem Statement

Demonstrating foundational 3D Computer Graphics primitives — hierarchical matrix transformations, perspective/orthographic projections, UV sphere mapping, point-source lighting, and custom binary BMP parsing — directly on OpenGL without high-level game engines, while preserving C++17 memory safety, frame-rate-independent motion, and automated testing.

## 3. Key Features

- **Frame-Rate-Independent Orbital Mechanics (`dt`):** `SolarSystemSimulation` advances planetary orbits, axial rotation (including Venus's retrograde spin), and Earth's Moon using real elapsed delta-time with `std::clamp` guards on speed (`0.2x`–`20.0x`), elevation (`0.0`–`1.5 rad`), and zoom (`2.5`–`75.0`).
- **Hardened RAII BMP Parser (`bmp_image.cpp`):** Standards-compliant 24-bit `BI_RGB` binary parser using `std::ifstream` and explicit little-endian byte decoding, enforcing dimension caps (`<= 8192`), `uint64_t` overflow checks, header `imageSize` consistency, top-down BMP flipping, and 4-byte scanline padding removal.
- **CWD-Independent Asset Resolution & Color Fallbacks:** Resolves `assets/textures/*.bmp` from the working directory, parent directory (`build/`), or executable path via `std::filesystem`, with per-planet fallback RGB colors if a texture is unavailable.
- **Dynamic Camera & Responsive 2D Telemetry HUD:** Tracks any celestial body (`0`–`8`) with mathematically matched right-handed coordinates and renders a responsive pixel-anchored 2D orthographic HUD displaying diameter, average temperature, orbital period, and live simulation speed.
- **Headless Asset Verification (`--verify-assets`):** Allows verifying all 11 BMP planetary textures without an X11 display server in CI and Docker containers.
- **Clean OpenGL Resource Lifecycle:** Explicitly frees `GLUquadricObj` and uploaded OpenGL textures via `cleanupScene()` on clean FreeGLUT loop exit.

## 4. Technology Stack

| Layer | Technologies |
| :--- | :--- |
| **Language** | C++17 (`-Wall -Wextra -Wpedantic -Werror -Wshadow -Wconversion`) |
| **Graphics & Windowing** | OpenGL (fixed-function compatibility profile), GLU, FreeGLUT |
| **Testing & Sanitizers** | `CTest`, `<cassert>`, AddressSanitizer & UndefinedBehaviorSanitizer (`-fsanitize=address,undefined`) |
| **Build & Automation** | CMake `3.16+`, GNU Make, multi-stage non-root Docker (`ubuntu:24.04`), GitHub Actions CI |

## 5. Architecture

```mermaid
flowchart TD
    subgraph Core["solar_core (Pure C++17 — Zero OpenGL, Tested via CTest + ASan/UBSan)"]
        SIM["simulation.hpp / simulation.cpp (dt step, <random> starfield, camera & std::clamp)"]
        BMP["bmp_image.hpp / bmp_image.cpp (Safe RAII BMP parser + std::filesystem resolver)"]
        TESTS["tests/test_simulation.cpp & tests/test_bmp_image.cpp"] --> SIM
        TESTS --> BMP
    end

    subgraph GL["OpenGL / FreeGLUT Presentation Layer"]
        TEX["texture_loader.cpp (GLuint texture upload)"] --> BMP
        HUD["hud.cpp (Viewport-responsive 2D orthographic HUD)"]
        MAIN["main.cpp (FreeGLUT callbacks, --verify-assets & cleanupScene)"] --> SIM
        MAIN --> TEX
        MAIN --> HUD
    end
```

## 6. Project Structure

```text
opengl-solar-system-sim/
├── .github/workflows/ci.yml      # CMake + CTest (ASan/UBSan), Makefile (-Werror) & Docker CI
├── assets/textures/              # 11 optimized 24-bit BMP planetary textures (3.80 MB)
├── docs/images/                  # 1280x720 OpenGL 3D screenshots (overview, Saturn, Earth & Moon)
├── include/
│   ├── planet.hpp                # OpenGL-free PlanetInfo, PlanetConfig & PlanetState structs
│   ├── bmp_image.hpp             # Hardened RAII BMP parser & asset path resolver
│   ├── simulation.hpp            # Pure SolarSystemSimulation & camera pose math
│   ├── texture_loader.hpp        # OpenGL texture upload wrapper
│   └── hud.hpp                   # Responsive 2D orthographic HUD interface
├── src/
│   ├── bmp_image.cpp
│   ├── simulation.cpp
│   ├── texture_loader.cpp
│   ├── hud.cpp
│   └── main.cpp                  # CLI flags (--verify-assets/--help) & FreeGLUT renderer
├── tests/
│   ├── test_bmp_image.cpp        # All 11 real BMPs + row padding + top-down + CWE-125/190/770 tests
│   └── test_simulation.cpp       # dt step, Venus retrograde, clamp bounds, camera & starfield tests
├── .dockerignore
├── CMakeLists.txt
├── Dockerfile                    # Multi-stage non-root Ubuntu 24.04 image
├── Makefile
├── LICENSE
├── README.md
└── README.pt-BR.md
```

## 7. Installation

### Prerequisites (Ubuntu / Debian)
```bash
sudo apt-get update
sudo apt-get install -y build-essential cmake freeglut3-dev libglu1-mesa-dev libgl1-mesa-dev
```

## 8. Usage

### Build & Run with CMake
```bash
git clone https://github.com/Elton1466/opengl-solar-system-sim.git
cd opengl-solar-system-sim
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j

# Launch interactive 3D window (works from repo root or inside build/)
./build/solar_system_sim

# Or run headless texture verification (no X11 required)
./build/solar_system_sim --verify-assets
```

### Build & Run with Makefile
```bash
make
./solar_system_sim
```

### Keyboard Controls

| Key | Action |
| :---: | :--- |
| `0` | Focus camera on the **Sun** (full Solar System view) |
| `1` – `8` | Track **Mercury** (`1`) through **Neptune** (`8`) |
| `W` / `S` | Increase / decrease camera elevation (`0.0`–`1.5 rad`) |
| `A` / `D` | Decrease / increase orbital speed (`0.2x`–`20.0x`) |
| `Space` | Pause / resume simulation |
| `+` / `-` | Zoom camera in / out (`2.5`–`75.0`) |
| `Esc` | Exit cleanly and free OpenGL resources |

### Docker
```bash
docker build -t opengl-solar-system-sim .

# Headless asset & binary verification inside the non-root container
docker run --rm opengl-solar-system-sim --verify-assets
```

## 9. Examples

Running `./solar_system_sim --verify-assets`:

```text
[OK] assets/textures/sun.bmp (512x256, 393216 bytes)
[OK] assets/textures/mercury.bmp (512x256, 393216 bytes)
...
[OK] assets/textures/saturn_ring.bmp (256x64, 49152 bytes)
Verified 11/11 BMP planetary textures successfully.
```

## 10. Testing

```bash
# Run CMake CTest with AddressSanitizer + UBSan
cmake -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON -DSOLAR_ENABLE_SANITIZERS=ON
cmake --build build -j
ctest --test-dir build --output-on-failure

# Or run the Makefile ASan/UBSan test target directly
make test
```

## 11. Roadmap

- Add mouse-drag camera azimuth orbit and toggle keys for orbital rings (`O`) and HUD visibility (`H`).

## 12. Known Limitations

- **Legacy OpenGL pipeline:** Uses the OpenGL fixed-function compatibility profile (`glBegin`/`glEnd`, `gluSphere`, `GL_LIGHT0`) rather than programmable GLSL shaders/VAOs, preserving the academic Computer Graphics scope.
- **Display server required for GUI:** Interactive 3D rendering requires a local OpenGL/X11 session (headless environments and Docker default to `--verify-assets`).
- **Visual rendering tests:** Automated CTest suites verify the pure C++17 simulation core and BMP parser under ASan/UBSan; GPU pixel output is validated manually.

## 13. Academic Context, Contributors & Transparency

Developed for **Computer Graphics** (*Computação Gráfica*) in the B.Sc. in Information Systems program at **IFSP — Campus São Paulo**, in collaboration with:

- **João Gustavo dos Santos** — [GitHub (@joaogust)](https://github.com/joaogust) · [LinkedIn](https://www.linkedin.com/in/joao-gustavo-dos-santos/)
- **Andrey Gustavo Segantin dos Santos** — [GitHub (@AndreyGustavo267)](https://github.com/AndreyGustavo267) · [LinkedIn](https://linkedin.com/in/andrey-gustavo-s-dos-santos-6691a333a)
- **Elton Lima Araujo** — [GitHub (@Elton1466)](https://github.com/Elton1466) · [LinkedIn](https://www.linkedin.com/in/elton-lima-araujo/)

*Original academic team repository:* [joaogust/Sistema_Solar_OpenGL](https://github.com/joaogust/Sistema_Solar_OpenGL).  
*AI Assistance Note: AI coding tools were used as a development assistant during C++17 modularization, BMP security hardening, unit test scaffolding, CMake/Docker/CI setup, and documentation. All engineering decisions and build validations were conducted and verified by the author.*

Licensed under the [MIT License](LICENSE).
