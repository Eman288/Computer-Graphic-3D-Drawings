# Two Rotating Wheels

## Overview

This project demonstrates a flat 2D scene built from triangle fans using
**C++ and OpenGL (GLUT)**.

Two wheels are drawn as `GL_TRIANGLES` fans with alternating colored segments.
The left and right arrow keys move both wheels horizontally and rotate them at
the same time.

## Features

- Drawing circular shapes as triangle fans with alternating colors.
- Translation followed by rotation, so each wheel spins around its own center.
- Keyboard input through `glutSpecialFunc` (left/right arrow keys).
- Aspect-correct orthographic view shared with the other demos.

## Technologies Used

- C++
- OpenGL
- GLUT
- Microsoft Visual Studio
- CMake

## Code Structure

| Function / Variable | Description |
|---|---|
| `RenderScene()` | Clears the window and draws both wheels. |
| `DrawWheel()` | Draws one wheel: camera reset, translate, rotate, fan of triangles. |
| `SpecialKeys()` | Moves and rotates both wheels on left/right arrow keys. |
| `ChangeSize()` | Delegates to `demo::Reshape` with a 2D depth range. |
| `xRot`, `positionXw1`, `positionXw2` | Current rotation and horizontal positions. |

## How to Run

1. Open `Wheels.vcxproj` using Microsoft Visual Studio.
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

The application displays two wheels side by side on a white background. Press
the right arrow key to move them to the right while they spin, and the left
arrow key to do the opposite.
