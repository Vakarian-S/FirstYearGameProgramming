# FirstYearGameProgramming

![C++](https://img.shields.io/badge/C%2B%2B-17-blue.svg)
![Platform](https://img.shields.io/badge/platform-Windows-lightgrey)
![Build](https://img.shields.io/badge/build-MSVC-success)

## Overview

**FirstYearGameProgramming** is a C++ game programming project developed during my **first year at Humber Polytechnic**.
The project demonstrates foundational real-time graphics programming concepts using **SDL2**, **OpenGL**, and **GLEW**, along with structured scene management, rendering, input handling, and mathematical collision logic.

The codebase reflects an academic learning environment and emphasizes clarity, correctness, and explicit design over abstraction-heavy frameworks.

---

## Language Standard

This project **must be compiled using C++17**.

> Earlier C++ standards are not supported.

Ensure your compiler is configured accordingly:

* **MSVC**: `/std:c++17`
* **GCC/Clang**: `-std=c++17`

---

## Math Library Acknowledgement

This project includes and relies on a **custom math library** provided by **Humber Polytechnic**, developed by:

* **Scott Fielder** (https://scottfielder.com/)
* **Umer Noor**

The library provides:

* Vector and matrix math
* Plane and triangle representations
* Dual quaternion math
* Geometric algebra utilities
* Collision and spatial reasoning helpers

This math library was supplied for instructional purposes and is used extensively throughout the project for:

* Collision detection
* Scene geometry
* Rendering calculations
* Transform logic

---

## Setup

Make sure the project is run with a `Win32` configuration, additionally the Run configuration should have the following environment:
```aiignore
%PATH%;$(ProjectDir)libraries\OpenGL\dll;$(ProjectDir)libraries\SDL\dll;$(LocalDebuggerEnvironment)
```

## Scene Overview


### Scene 0 (Graphics)

![Scene 0 Graphics](images/Scene0g.png)

**Overview**

This scene serves as an introduction to the rendering pipeline. It demonstrates basic OpenGL setup, mesh rendering, shader usage, and object transformation. The goal of this scene is to establish a stable graphics foundation used throughout the rest of the project.

**Controls**

* None

---

### Scene 0 (Physics)

![Scene 0 Physics](images/Scene0p.png)

**Overview**

This scene introduces fundamental physics-related concepts. In this case, the use of quaternions for rotation and the
handling of a ball rolling down a plane with gravity

**Controls**

* `P` Turns wireframe mode on/off
* `WASD` changes the orientation of the plane

---

### Scene 1 (Graphics)

![Scene 1 Graphics](images/Scene1g.png)

**Overview**

This scene expands on graphical concepts by introducing camera control, viewport handling, and more advanced shader uniform usage. It introduces the concept of sending multiple lights to the GPU

**Controls**

* `W` Turns wireframe mode on/off

---

### Scene 2 (Graphics)

![Scene 2 Graphics](images/Scene2g.png)

**Overview**

This graphics assignment focuses on parenting model matrices together in conjunction with the application of a skybox and more lights.
As a bonus it includes a feature that rotates the eyes to follow the camera by reading the SDL mouse position

**Controls**

* `W` Turns wireframe mode on/off
* Move the mouse to have the eyes follow
* Hold Left click while moving the mouse to rotate the object

---

### Scene 2 (Physics)

![Scene 2 Physics](images/Scene2p.png)

**Overview**

A demo of a Snooker game, this scene focuses on collision detection between multiple spheres. One of the most complete scenes
as the game can be "played" as balls disappear when they collide with the table pockets. It also includes camera features that 
change whenever you take a shot.

**Controls**

* `SPACE` Shoots the ball
* Hold Left click and move the mouse to move the camera and angle the shot
* Wait for a bit after taking a shot for the camera to back to the initial position and be able to take the shot again

---

### Scene 3 (Graphics)

![Scene 3 Graphics](images/Scene3g.png)

**Overview**

This scene was used to test reflections of objects with a skybox.

**Controls**

* Hold Left click while moving the mouse to rotate the object

---

### Scene 3 (Physics)

![Scene 3 Physics](images/Scene3p.png)

**Overview**

This scene was focused on building rod constraint physics calculations for the "tentacles" of a jellyfish

**Controls**

* Hold Left click while moving the mouse to rotate the camera
* `WASD` to move the jellyfish around.

---

### Scene 4 (Graphics) — `scene4_g`

![Scene 4 Graphics](images/Scene4g.png)

**Overview**

The final scene of the project mixes most of the graphics knowledge. Creating a jellyfish with tentacles limited by rod constraints, while having reflections and multiple lights in the scene
it additionally includes the feature of creating terrain using tesselation to create the "mountains"

**Controls**

* Hold Left click while moving the mouse to rotate the camera

---
## Scene Switching (Keyboard Controls)

Scenes can be switched at runtime using the **function keys**:

| Key   | Scene            |
| ----- | ---------------- |
| `ESC` | Exit application |
| `F1`  | `scene0_g`       |
| `F2`  | `scene0_p`       |
| `F3`  | `scene1_g`       |
| `F4`  | `scene2_g`       |
| `F5`  | `scene2_p`       |
| `F6`  | `scene3_g`       |
| `F7`  | `scene3_p`       |
| `F8`  | `scene4_g`       |

---

## Dependencies

* **SDL2**
* **SDL2_image**
* **OpenGL**
* **GLEW**
* **MSVC (Windows)**

All dependencies must match the project’s target architecture (Win32 or x64).

---

## Academic Context

This project represents **my personal work completed during my first year at Humber Polytechnic** as part of the Game Programming curriculum.

It reflects:

* Early-stage engine architecture
* Emphasis on correctness and readability
* Progressive introduction to graphics and physics concepts

---

## License

This repository is intended for **educational and portfolio purposes**.
Third-party libraries and provided academic materials remain the property of their respective authors.

---
