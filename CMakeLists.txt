cmake_minimum_required(VERSION 3.16)

project(ComputerGraphic3DDrawings LANGUAGES CXX)

# The demos only need C++11 features; keep the requirement explicit so that
# any compiler default works.
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenGL REQUIRED)

# Works with both classic GLUT and FreeGLUT. On Windows the easiest way to get
# the development files is MSYS2:
#   pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-freeglut
# On macOS: brew install freeglut
# On Debian/Ubuntu: sudo apt install freeglut3-dev
find_package(GLUT REQUIRED)

# Each folder in this repository is a standalone demo. They all share the
# header-only helpers in common/gl_demo.h.
function(add_drawing target source)
    add_executable(${target} ${source})

    target_include_directories(${target} PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/common
        ${GLUT_INCLUDE_DIR})

    target_link_libraries(${target} PRIVATE OpenGL::GL ${GLUT_LIBRARIES})
endfunction()

add_drawing(Cube    3D_Drawings/Cube_Rotating.cpp)
add_drawing(Cone    Cone/Cone.cpp)
add_drawing(Rhombus Rhombus/Rhombus.cpp)
add_drawing(Wheels  Wheels/Wheels.cpp)
