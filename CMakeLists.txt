cmake_minimum_required(VERSION 3.16)
project(opengl_solar_system_sim VERSION 2.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(SOLAR_ENABLE_SANITIZERS "Build unit tests with AddressSanitizer and UBSan" OFF)

# OpenGL-independent core library (BMP parser + orbital simulation math)
add_library(solar_core STATIC
    src/bmp_image.cpp
    src/simulation.cpp
)

target_include_directories(solar_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_options(solar_core PRIVATE
    -Wall
    -Wextra
    -Wpedantic
    -Wshadow
    -Wconversion
)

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
    -Wshadow
    -Wconversion
)

target_link_libraries(solar_system_sim PRIVATE
    solar_core
    OpenGL::GL
    OpenGL::GLU
    GLUT::GLUT
)

include(CTest)
if(BUILD_TESTING)
    add_executable(test_bmp_image tests/test_bmp_image.cpp)
    target_link_libraries(test_bmp_image PRIVATE solar_core)
    target_compile_options(test_bmp_image PRIVATE -Wall -Wextra -Wpedantic -Wshadow)

    add_executable(test_simulation tests/test_simulation.cpp)
    target_link_libraries(test_simulation PRIVATE solar_core)
    target_compile_options(test_simulation PRIVATE -Wall -Wextra -Wpedantic -Wshadow)

    if(SOLAR_ENABLE_SANITIZERS)
        foreach(test_target test_bmp_image test_simulation)
            target_compile_options(${test_target} PRIVATE -g -O1 -fsanitize=address,undefined)
            target_link_options(${test_target} PRIVATE -fsanitize=address,undefined)
        endforeach()
    endif()

    add_test(NAME bmp_image_tests COMMAND test_bmp_image WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR})
    add_test(NAME simulation_tests COMMAND test_simulation WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR})
    add_test(NAME headless_asset_verification COMMAND solar_system_sim --verify-assets WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR})
endif()
