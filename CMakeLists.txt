cmake_minimum_required(VERSION 3.16)
project(opengl_solar_system_sim LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(OpenGL REQUIRED)
find_package(GLUT REQUIRED)

add_executable(solar_system_sim
    src/main.cpp
    src/texture_loader.cpp
    src/hud.cpp
)

target_include_directories(solar_system_sim PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${OPENGL_INCLUDE_DIR}
    ${GLUT_INCLUDE_DIR}
)

target_compile_options(solar_system_sim PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

target_link_libraries(solar_system_sim PRIVATE
    OpenGL::GL
    OpenGL::GLU
    GLUT::GLUT
)
