# 🚀 Space Shooter Game

A modern, high-performance 2D arcade space shooter game built from scratch using **C++** and **Modern OpenGL (Core Profile)**. 

This project demonstrates core game engineering principles, focusing on low-level rendering, smooth physics, and clean code architecture without relying on heavy commercial game engines.

---

## ✨ Key Engineering Features

* **💎 Modern OpenGL Pipeline:** Custom Vertex and Fragment shaders handling real-time rendering and automated alpha-transparency (chroma keying).
* **🕹️ Premium Game Feel:** Fluid spaceship movement built with kinetic physics, incorporating acceleration, deceleration, and custom friction curves.
* **👾 Dynamic Enemy Patterns:** Real-time spawning system with smooth, non-linear sine-wave ($sin$) movement configuration.
* **💥 Frame-Based Animations:** Explosion sequences managed dynamically by slicing a single texture sheet (UV mapping) at runtime to save GPU memory.
* **🎬 Screen-Shake Effects:** Micro-stutter and visual feedback triggered immediately during player-enemy collisions for an immersive arcade feel.
* **♻️ Memory Optimization:** Strict object-lifecycle control using status flags to recycle active/inactive bullet and enemy vectors safely.

---

## 🛠️ Tech Stack

* **Programming Language:** C++
* **Graphics API:** Modern OpenGL v3.3 (Core Profile)
* **Window & Input Management:** GLFW 3
* **OpenGL Loading Library:** GLAD
* **Image Loading Library:** `stb_image`

---

## 📁 Project Directory

```text
AirHockey/
├── 📂 AirHockey/
│   ├── 📂 assets/           # Game textures and explosion sprite sheets
│   ├── 📂 include/          # Dependency headers (GLFW, GLAD)
│   ├── 📂 libs/             # Compiled binaries (.lib files)
│   ├── 📄 Collision.cpp     # AABB collision detection logic
│   ├── 📄 Game.cpp          # Core game loop, spawning algorithms, and states
│   ├── 📄 Globals.cpp       # Global variables and object vectors
│   ├── 📄 Renderer.cpp      # Dynamic VBO/VAO vertex drawing setup
│   ├── 📄 Shader.cpp        # GLSL shader compilation and program linking
│   └── 📄 Texture.cpp       # GPU texture generation and configuration
├── 📄 AirHockey.sln         # Visual Studio Solution File
└── 📄 README.md             # Project documentation


## 🎮 How to Play

* **`Left / Right Arrows`:** Move your spaceship smoothly across the screen.
* **`Spacebar`:** Fire continuous, high-speed lasers.
* **`R Key`:** Instantly restart the game after a Game Over.
* **Game Rules:** You lose if **8 enemy planes escape** your defense grid, or if you **take 4 direct hits** from enemy ships.



## 📄 License

Distributed under the MIT License. See `LICENSE` for details.

---
Developed with passion and precision by **[Bashar Al-Sufyani](https://github.com/basharDev25)** 💻