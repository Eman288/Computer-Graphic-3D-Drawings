# Rotating 3D Cube

## Overview

This project demonstrates how to draw and animate a 3D cube using **C++ and OpenGL (GLUT)**.

The cube has six different colored faces and rotates continuously around the X and Y axes.

## Features

- Drawing a 3D cube using `GL_QUADS`.
- Assigning a different color to each face.
- Continuous rotation around the X and Y axes.
- Automatically reversing the rotation direction when reaching 0° or 360°.
- Using depth testing to display the cube faces correctly.
- Maintaining the correct view proportions when resizing the window.

## Technologies Used

- C++
- OpenGL
- GLUT
- Microsoft Visual Studio

## Code Structure

| Function / Variable | Description |
|---|---|
| `RenderScene()` | Draws the cube and applies rotation. |
| `TimerFunction()` | Updates rotation angles and controls animation speed and direction. |
| `Setup()` | Initializes OpenGL settings and enables depth testing. |
| `ChangeSize()` | Adjusts the viewport and viewing area when the window is resized. |
| `main()` | Initializes GLUT and registers the required callback functions. |
| `rotationX`, `rotationY` | Store the current rotation angles. |
| `stepX`, `stepY` | Control rotation speed and direction. |

## How to Run

1. Open `3D_Drawings.sln` using Microsoft Visual Studio.
2. Make sure OpenGL and GLUT are properly configured.
3. Select the appropriate platform (Win32/x64) according to your GLUT libraries.
4. Build the project using `Ctrl + Shift + B`.
5. Run using `Ctrl + F5` or `F5`.

## Output

The application displays a continuously rotating 3D cube with six different colored faces on a white background.
