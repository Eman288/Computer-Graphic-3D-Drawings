# Computer Graphics – 3D Drawings

This repository contains a collection of 3D drawing projects implemented using **C++ and OpenGL (GLUT)**.

Each project demonstrates different concepts in 3D computer graphics, including object drawing, transformations, and rotation.

## Repository Structure

```text
Computer-Graphic-3D-Drawings/
│
├── 3D_Drawings/
│   ├── 3D_Drawings.sln
│   ├── 3D_Drawings.vcxproj
│   └── Cube_Rotating.cpp
│
├── Cone/
│   ├── Cone.cpp
│   └── Cone.vcxproj
│
├── Rhombus/
│   ├── Rhombus.cpp
│   └── Rhombus.vcxproj
│
├── Wheels/
│   ├── Wheels.cpp
│   └── Wheels.vcxproj
│
├── common/
│   └── gl_demo.h          header-only helpers shared by every demo
│
├── CMakeLists.txt
├── .gitignore
└── README.md
```

### Projects

| Folder | Description |
|---|---|
| `3D_Drawings` | Rotating 3D cube: six colored faces, continuous rotation around X and Y. |
| `Cone` | 3D cone: triangle body with alternating colors and a circular `GL_TRIANGLE_FAN` base. |
| `Rhombus` | 3D rhombus (octahedron): a square equator with a pyramid on top and a mirrored one below. |
| `Wheels` | Two 2D wheels that move and spin with the left/right arrow keys. |

## Shared helpers (`common/gl_demo.h`)

All demos draw with the same skeleton, so the duplicated parts live in one
header-only file:

| Helper | Purpose |
|---|---|
| `demo::Reshape` | Viewport + aspect-correct `glOrtho` projection. |
| `demo::EnableLighting` | One positional light with flat per-face shading. |
| `demo::EnableBackFaceCulling` | Enables `GL_CULL_FACE` for CCW faces. |
| `demo::TriangleNormal` | Computes and sets the flat normal of a triangle. |
| `demo::Spinner` | Continuous, wall-clock driven rotation (degrees per second). |

Because it is header-only, the Visual Studio projects do not need to be
modified to use it.

## Technologies Used

- C++
- OpenGL
- GLUT (OpenGL Utility Toolkit)
- Microsoft Visual Studio
- CMake

## Requirements

Before running the projects, make sure you have:

- Microsoft Visual Studio with C++ development tools installed (or any C++ compiler).
- OpenGL and GLUT libraries properly configured.
- The required GLUT runtime DLL available on your system.

## How to Run

### Visual Studio

1. Clone or download this repository.

2. Open the desired project using Visual Studio:
   - **3D_Drawings:** Open `3D_Drawings.sln`.
   - **Cone / Rhombus / Wheels:** Open the matching `.vcxproj`.

3. Make sure the project is configured with the correct OpenGL and GLUT include directories, library directories, and linker dependencies.

4. Select the appropriate build configuration and platform (Debug/Release and Win32/x64) to match your installed GLUT libraries.

5. Build the project using `Ctrl + Shift + B`.

6. Run the project using `Ctrl + F5` or `F5`.

### CMake (Windows, Linux and macOS)

Build every demo at once with either classic GLUT or FreeGLUT installed:

```bash
cmake -B build
cmake --build build
```

The four executables (`Cube`, `Cone`, `Rhombus`, `Wheels`) are written to the
`build` directory.

## Notes

- Each project can be opened and run independently.
- Make sure the GLUT library architecture matches the selected project platform.
- The 3D demos (`Cube`, `Cone`, `Rhombus`) rotate around their own center and
  use back-face culling plus a single light source; `Wheels` is a flat 2D scene
  driven by the keyboard.
- For project-specific details and code explanations, refer to the README file inside each project folder.

---

**Author:** [Eman Tamam](https://github.com/Eman288)
