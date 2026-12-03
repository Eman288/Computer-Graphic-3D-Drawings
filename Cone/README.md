# 3D Cone

## Overview

This project demonstrates how to draw a 3D cone using **C++ and OpenGL (GLUT)**.

The cone is created using triangles to form its body and a triangle fan to draw its circular base.

## Features

- Drawing a 3D cone using `GL_TRIANGLES`.
- Creating the circular base using `GL_TRIANGLE_FAN`.
- Using alternating colors for the cone body.
- Applying rotation transformations.
- Using depth testing to display 3D objects correctly.
- Maintaining the correct view proportions when resizing the window.

## Technologies Used

- C++
- OpenGL
- GLUT
- Microsoft Visual Studio

## Code Structure

| Function / Variable | Description |
|---|---|
| `RenderScene()` | Draws the cone body and its circular base. |
| `TimerFunction()` | Updates rotation angles and controls animation. |
| `Setup()` | Initializes OpenGL settings and enables depth testing. |
| `ChangeSize()` | Adjusts the viewport and viewing area when the window is resized. |
| `main()` | Initializes GLUT and registers the required callback functions. |
| `rotationX`, `rotationY`, `rotationZ` | Store the rotation angles. |
| `stepX`, `stepY`, `stepZ` | Control rotation speed and direction. |

## How to Run

1. Open `Cone.vcxproj` using Microsoft Visual Studio.
2. Make sure OpenGL and GLUT are properly configured.
3. Select the appropriate platform (Win32/x64) according to your GLUT libraries.
4. Build the project using `Ctrl + Shift + B`.
5. Run using `Ctrl + F5` or `F5`.

## Output

The application displays a 3D cone with a circular purple base, alternating pink and green body sections, and a black background.

---

**Author:** [Eman Tamam](https://github.com/Eman288)
