<div align="center">

# Simulação 3D do Sistema Solar em OpenGL (C++17 / FreeGLUT)

**Simulação interativa 3D do Sistema Solar em C++17 e OpenGL/FreeGLUT — com núcleo desacoplado sem OpenGL (`SolarSystemSimulation` + parser BMP RAII endurecido), mecânica orbital por `dt` real, texturas UV, anéis de Saturno, Lua da Terra, campo estelar com 2.000 estrelas, HUD 2D responsivo e testes CTest + ASan/UBSan.**

[![CI](https://img.shields.io/github/actions/workflow/status/Elton1466/opengl-solar-system-sim/ci.yml?style=flat-square&label=CI)](https://github.com/Elton1466/opengl-solar-system-sim/actions)
[![C++17](https://img.shields.io/badge/C%2B%2B-17_%2B_ASan%2FUBSan-00599C?style=flat-square&logo=cplusplus&logoColor=white)](https://isocpp.org/)
[![OpenGL](https://img.shields.io/badge/OpenGL-FreeGLUT-5586A4?style=flat-square&logo=opengl&logoColor=white)](https://www.opengl.org/)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg?style=flat-square)](LICENSE)

> [🇺🇸 Read the English documentation](README.md)

</div>

---

## 1. Visão Geral

O `opengl-solar-system-sim` é uma simulação interativa 3D em C++17 + OpenGL/FreeGLUT modelando o Sol, os 8 planetas, a Lua da Terra, os anéis inclinados de Saturno e 2.000 estrelas distribuídas esfericamente. O projeto isola a física orbital e o parser binário BMP (`solar_core`) da camada OpenGL, permitindo testar toda a lógica e validar as 11 texturas planetárias automaticamente via CTest e AddressSanitizer/UBSan em CI *headless*.

### Capturas de Tela

![Visão geral 3D do Sistema Solar em OpenGL com Sol, órbitas, planetas, campo estelar e HUD 2D de telemetria](docs/images/solar-system-overview.png)

| Close-up de Saturno e Anéis (`6`) | Close-up da Terra e Lua (`3`) |
| :---: | :---: |
| ![Saturno e anéis texturizados inclinados com HUD de telemetria](docs/images/saturn-rings-closeup.png) | ![Terra e Lua em órbita com HUD de telemetria](docs/images/earth-moon-closeup.png) |

## 2. Principais Funcionalidades

- **Mecânica Orbital Independente de FPS (`dt`):** `SolarSystemSimulation` avança órbitas, rotação axial (incluindo rotação retrógrada de Vênus) e órbita da Lua usando delta-time real, com limites protegidos por `std::clamp` para velocidade (`0.2x`–`20.0x`), elevação (`0.0`–`1.5 rad`) e zoom (`2.5`–`75.0`).
- **Parser BMP RAII Endurecido (`bmp_image.cpp`):** Lê arquivos BMP 24-bit `BI_RGB` com `std::ifstream` e decodificação little-endian explícita, validando limite de dimensões (`<= 8192`), overflow em `uint64_t`, consistência de `imageSize`, BMPs *top-down* e remoção de *row padding* de 4 bytes.
- **Resolução Portável de Assets & Cores Fallback:** Localiza `assets/textures/*.bmp` via `std::filesystem` a partir da raiz, de `build/` ou do caminho do executável, aplicando cores RGB de fallback caso alguma textura falhe.
- **Câmera Dinâmica & HUD 2D Responsivo:** Acompanha qualquer astro (`0`–`8`) e renderiza painel de telemetria ancorado às dimensões reais da janela (`windowWidth`/`windowHeight`).
- **Verificação Headless (`--verify-assets`):** Valida as 11 texturas `.bmp` sem exigir servidor gráfico X11, usado no CI e no container Docker non-root.

## 3. Como Compilar, Testar e Executar

### Pré-requisitos (Ubuntu / Debian)
```bash
sudo apt-get update
sudo apt-get install -y build-essential cmake freeglut3-dev libglu1-mesa-dev libgl1-mesa-dev
```

### Build & Testes (CMake ou Makefile)
```bash
git clone https://github.com/Elton1466/opengl-solar-system-sim.git
cd opengl-solar-system-sim

# Via CMake + CTest com ASan/UBSan
cmake -B build -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=ON -DSOLAR_ENABLE_SANITIZERS=ON
cmake --build build -j
ctest --test-dir build --output-on-failure

# Executar simulação 3D interativa
./build/solar_system_sim

# Ou via Makefile
make test
./solar_system_sim
```

### Docker (Multi-Stage Non-Root)
```bash
docker build -t opengl-solar-system-sim .
docker run --rm opengl-solar-system-sim --verify-assets
```

## 4. Limitações Conhecidas

- **Pipeline OpenGL legado:** Utiliza *fixed-function* (`glBegin`/`glEnd`, `gluSphere`, `GL_LIGHT0`) em vez de shaders GLSL programáveis, preservando o escopo da disciplina acadêmica.
- **Servidor gráfico necessário para GUI:** A janela 3D interativa exige sessão X11/OpenGL local; ambientes *headless* e Docker executam `--verify-assets`.

## 5. Contexto Acadêmico, Equipe & Transparência

Desenvolvido para a disciplina **Computação Gráfica** no Bacharelado em Sistemas de Informação do **IFSP — Campus São Paulo**, em conjunto com:

- **João Gustavo dos Santos** — [GitHub (@joaogust)](https://github.com/joaogust) · [LinkedIn](https://www.linkedin.com/in/joao-gustavo-dos-santos/)
- **Andrey Gustavo Segantin dos Santos** — [GitHub (@AndreyGustavo267)](https://github.com/AndreyGustavo267) · [LinkedIn](https://linkedin.com/in/andrey-gustavo-s-dos-santos-6691a333a)
- **Elton Lima Araujo** — [GitHub (@Elton1466)](https://github.com/Elton1466) · [LinkedIn](https://www.linkedin.com/in/elton-lima-araujo/)

*Repositório acadêmico original da equipe:* [joaogust/Sistema_Solar_OpenGL](https://github.com/joaogust/Sistema_Solar_OpenGL).  
*Nota sobre uso de IA: Ferramentas de IA foram utilizadas como apoio na modularização em C++17, blindagem de segurança do parser BMP, criação de testes unitários, configuração de CMake/Docker/CI e documentação. Todas as decisões técnicas e validações foram conduzidas e verificadas pelo autor.*

Distribuído sob a licença [MIT](LICENSE).
