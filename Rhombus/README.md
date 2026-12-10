# Rotating 3D Rhombus (Octahedron)

## Overview

This project demonstrates how to draw and animate a 3D rhombus using **C++ and OpenGL (GLUT)**.

The shape is an octahedron: a square "equator" with a four-sided pyramid on top
and a mirrored pyramid below. It rotates continuously around the Y axis.

## Features

- Drawing a closed 3D solid from eight `GL_TRIANGLES` plus a square base.
- Defining the shape around the origin so it spins in place.
- Consistent counter-clockwise winding and `GL_CULL_FACE`.
- Flat per-face normals with a single positional light.
- Continuous rotation driven by wall-clock time (degrees per second).
- Correct view proportions when the window is resized.

## Technologies Used

- C++
- OpenGL
- GLUT
- Microsoft Visual Studio
- CMake

## Code Structure

| Function / Variable | Description |
|---|---|
| `RenderScene()` | Draws the top pyramid, the bottom pyramid and the base. |
| `TimerFunction()` | Advances `demo::Spinner` and schedules the next frame. |
| `Setup()` | Creates the context state: depth test, culling, lighting. |
| `ChangeSize()` | Delegates to `demo::Reshape` for an aspect-correct view. |
| `spinner` | Holds the rotation angle and the speed in degrees per second. |
| `corners` | The four corners of the square equator, CCW seen from above. |

## How to Run

1. Open `Rhombus.vcxproj` using Microsoft Visual Studio.
2. Make sure OpenGL and GLUT are properly configured.
3. Select the appropriate platform (Win32/x64) according to your GLUT libraries.
4. Build the project using `Ctrl + Shift + B`.
5. Run using `Ctrl + F5` or `F5`.

Alternatively, build every demo with CMake from the repository root:

```bash
cmake -B build
cmake --build build
```

## Output

The application displays an octahedron with four differently colored faces on
each pyramid, rotating around the Y axis, on a white background.

## Related Issues

- #1 – animation timing and continuous rotation.
- #2 – centered geometry, consistent winding, culling and lighting.
