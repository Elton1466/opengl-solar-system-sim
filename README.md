<div align="center">

# OpenGL 3D Solar System Simulation (C++17 / FreeGLUT)

**Interactive 3D Solar System simulation built in modern C++17 with OpenGL, GLU, and FreeGLUT — featuring orbital mechanics, UV-mapped planetary textures, Saturn's rings, Earth's Moon, a 2,000-star skybox, dynamic planet-tracking camera, and a real-time 2D telemetry HUD.**

[🇺🇸 English](#-english) · [🇧🇷 Português](#-português)

[![CI](https://img.shields.io/github/actions/workflow/status/Elton1466/opengl-solar-system-sim/ci.yml?style=flat-square&label=CI)](https://github.com/Elton1466/opengl-solar-system-sim/actions)
[![C++](https://img.shields.io/badge/C%2B%2B-17-00599C?style=flat-square&logo=cplusplus&logoColor=white)](https://isocpp.org/)
[![OpenGL](https://img.shields.io/badge/OpenGL-FreeGLUT-5586A4?style=flat-square&logo=opengl&logoColor=white)](https://www.opengl.org/)
[![CMake](https://img.shields.io/badge/Build-CMake_%2B_Make-064F8C?style=flat-square&logo=cmake&logoColor=white)](#building--running)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg?style=flat-square)](LICENSE)

</div>

---

## 🇺🇸 English

### Problem & Solution

- **Problem:** Demonstrating core 3D Computer Graphics primitives — hierarchical matrix transformations, perspective projection, UV sphere mapping, point-source lighting, and 2D orthographic HUD overlays — without relying on high-level game engines.
- **Solution:** A modular C++17 OpenGL/FreeGLUT engine modeling the Sun, all 8 planets, Earth's Moon, and Saturn's inclined ring system with custom standards-compliant BMP texture loading, real-time camera tracking, and a sci-fi 2D HUD.

### Key Features

- **Hierarchical 3D Transformations:** Nested OpenGL matrix stacks (`glPushMatrix` / `glPopMatrix`) drive planetary orbits around the Sun, axial spin (including Venus's retrograde rotation), Earth's orbiting Moon, and Saturn's tilted ring geometry.
- **Custom BMP Texture Loader & UV Mapping:** Standards-compliant binary BMP parser (`std::memcpy` header decoding, `GL_BGR` pixel format, linear filtering) mapped onto `GLUquadricObj` spheres and a textured `GL_QUAD_STRIP` ring.
- **Dynamic Point Lighting & Starfield:** Point light (`GL_LIGHT0`) emitted from the origin illuminates each planet realistically against a spherical distribution of 2,000 procedural stars.
- **Interactive Camera & Telemetry HUD:** Focus on any celestial body (`0`–`8`), adjust orbital simulation speed, pause/resume, tilt camera elevation, and inspect real-time physical telemetry (diameter, average temperature, orbital period) in an orthographic 2D overlay.

### Rendering Loop Architecture

```mermaid
flowchart LR
    Timer[60 FPS Timer · 16ms] --> State[Update Orbital & Axial Angles]
    State --> Camera[Dynamic gluLookAt Target Tracking]
    Camera --> Stars[3D Starfield · 2,000 Stars]
    Stars --> Sun[Emissive Sun + GL_LIGHT0 Point Light]
    Sun --> Planets[8 Planets + Earth's Moon + Saturn Rings]
    Planets --> HUD[2D Orthographic Telemetry HUD]
    HUD --> Swap[Double Buffer Swap]
```

### Keyboard Controls

| Key | Action |
| :---: | :--- |
| `0` | Focus camera on the **Sun** (full Solar System view) |
| `1` – `8` | Track **Mercury** (`1`) through **Neptune** (`8`) |
| `W` / `S` | Increase / decrease camera elevation angle |
| `A` / `D` | Decrease / increase orbital simulation speed |
| `Space` | Pause / resume simulation |
| `+` / `-` | Zoom camera in / out |
| `Esc` | Exit simulation |

### Building & Running

#### Prerequisites (Ubuntu / Debian)
```bash
sudo apt-get update
sudo apt-get install -y build-essential cmake freeglut3-dev libglu1-mesa-dev libgl1-mesa-dev
```

#### Build with CMake
```bash
git clone https://github.com/Elton1466/opengl-solar-system-sim.git
cd opengl-solar-system-sim
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/solar_system_sim
```

#### Build with Makefile
```bash
make
./solar_system_sim
```

### Academic Context & Contributors

Developed for **Computer Graphics** (*Computação Gráfica*) in the B.Sc. in Information Systems program at **IFSP — Campus São Paulo**, in collaboration with:

- **João Gustavo dos Santos** — [GitHub (@joaogust)](https://github.com/joaogust) · [LinkedIn](https://www.linkedin.com/in/joao-gustavo-dos-santos/)
- **Andrey Gustavo Segantin dos Santos** — [GitHub (@AndreyGustavo267)](https://github.com/AndreyGustavo267) · [LinkedIn](https://linkedin.com/in/andrey-gustavo-s-dos-santos-6691a333a)
- **Elton Lima Araujo** — [GitHub (@Elton1466)](https://github.com/Elton1466) · [LinkedIn](https://www.linkedin.com/in/elton-lima-araujo/)

*Original academic team repository:* [joaogust/Sistema_Solar_OpenGL](https://github.com/joaogust/Sistema_Solar_OpenGL). This portfolio edition removes committed binaries (`a.out`), optimizes planetary textures from 60.5 MB down to 3.8 MB, modularizes the source code into C++17 headers/units (`-Wall -Wextra -Wpedantic -Werror` clean), and adds CMake, Makefile, Dockerfile, GitHub Actions CI, and bilingual documentation.

### AI Assistance Note

AI coding tools were used as a development assistant during C++17 modularization, strict compiler warning remediation, texture optimization, CMake/CI setup, and bilingual documentation. All technical decisions and build validations were reviewed and verified by the author.

### License & Contact

Licensed under the [MIT License](LICENSE).  
**Portfolio Maintainer:** Elton Lima Araujo · [LinkedIn](https://www.linkedin.com/in/elton-lima-araujo/) · [Email](mailto:eltonlimaaraujo@outlook.com) · [Portfolio](https://portfolio-elton-araujo.vercel.app/)

---

## 🇧🇷 Português

### Problema & Solução

- **Problema:** Demonstrar na prática os fundamentos de Computação Gráfica 3D — transformações hierárquicas de matrizes, projeção em perspectiva, mapeamento UV em esferas, iluminação pontual e HUD ortográfico 2D — diretamente em OpenGL sem motores prontos.
- **Solução:** Simulação interativa modular em **C++17 + OpenGL/FreeGLUT** representando o Sol, os 8 planetas, a Lua e os anéis inclinados de Saturno, com carregador BMP próprio, câmera que acompanha o planeta selecionado e HUD de telemetria em tempo real.

### Como Compilar e Executar

```bash
# Instalar dependências (Ubuntu/Debian)
sudo apt-get install -y build-essential cmake freeglut3-dev libglu1-mesa-dev libgl1-mesa-dev

# Compilar e executar via Makefile
make && ./solar_system_sim

# Ou via CMake
cmake -B build -DCMAKE_BUILD_TYPE=Release && cmake --build build -j && ./build/solar_system_sim
```

### Contexto Acadêmico & Equipe

Projeto desenvolvido para a disciplina **Computação Gráfica** no Bacharelado em Sistemas de Informação do **IFSP — Campus São Paulo**, em conjunto com:

- **João Gustavo dos Santos** — [GitHub (@joaogust)](https://github.com/joaogust) · [LinkedIn](https://www.linkedin.com/in/joao-gustavo-dos-santos/)
- **Andrey Gustavo Segantin dos Santos** — [GitHub (@AndreyGustavo267)](https://github.com/AndreyGustavo267) · [LinkedIn](https://linkedin.com/in/andrey-gustavo-s-dos-santos-6691a333a)
- **Elton Lima Araujo** — [GitHub (@Elton1466)](https://github.com/Elton1466) · [LinkedIn](https://www.linkedin.com/in/elton-lima-araujo/)

*Repositório acadêmico original da equipe:* [joaogust/Sistema_Solar_OpenGL](https://github.com/joaogust/Sistema_Solar_OpenGL).

### Nota sobre Uso de IA

Ferramentas de IA foram utilizadas como apoio na modularização em C++17, correção de avisos de compilação, otimização de texturas, configuração de CMake/CI e documentação bilíngue. Todas as decisões técnicas e validações de build foram revisadas e verificadas pelo autor.

### Licença & Contato

Distribuído sob a licença [MIT](LICENSE).  
**Responsável pelo portfólio:** Elton Lima Araujo · [LinkedIn](https://www.linkedin.com/in/elton-lima-araujo/) · [E-mail](mailto:eltonlimaaraujo@outlook.com) · [Portfólio](https://portfolio-elton-araujo.vercel.app/)

---

<div align="center">

[↑ Back to Top / Voltar ao topo](#opengl-3d-solar-system-simulation-c17--freeglut)

</div>
