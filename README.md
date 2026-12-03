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
├── .gitignore
└── README.md
```

### Projects

| Folder | Description |
|---|---|
| `3D_Drawings` | Contains the 3D cube drawing and rotation project. |
| `Cone` | Contains the cone drawing project. |

Each project folder contains its own source code and Visual Studio project files.

## Technologies Used

- C++
- OpenGL
- GLUT (OpenGL Utility Toolkit)
- Microsoft Visual Studio

## Requirements

Before running the projects, make sure you have:

- Microsoft Visual Studio with C++ development tools installed.
- OpenGL and GLUT libraries properly configured.
- The required GLUT runtime DLL available on your system.

## How to Run

1. Clone or download this repository.

2. Open the desired project using Visual Studio:
   - **3D_Drawings:** Open `3D_Drawings.sln`.
   - **Cone:** Open `Cone.vcxproj`.

3. Make sure the project is configured with the correct OpenGL and GLUT include directories, library directories, and linker dependencies.

4. Select the appropriate build configuration and platform (Debug/Release and Win32/x64) to match your installed GLUT libraries.

5. Build the project using `Ctrl + Shift + B`.

6. Run the project using `Ctrl + F5` or `F5`.

## Notes

- Each project can be opened and run independently.
- Make sure the GLUT library architecture matches the selected project platform.
- For project-specific details and code explanations, refer to the README file inside each project folder (when available).

---

**Author:** [Eman Tamam](https://github.com/Eman288)
