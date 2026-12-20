# Space Shooter

A small 2D arcade shooter written in C++ with OpenGL 3.3, GLFW, GLAD, and `stb_image`. The Visual Studio solution and project folder are still named `AirHockey`; the game window identifies the game as Space Shooter.

## Gameplay

- Use the Left and Right arrow keys to move the ship.
- The game fires bullets automatically at a fixed interval; there is no Spacebar firing control in the current code.
- Press `R` after Game Over to restart.
- Enemies move down the screen with a horizontal oscillation. The game ends when 8 enemies escape or the player is hit 4 times.
- Destroyed enemies add 10 points, which are currently written to the console.

## Dependencies

- Windows and Visual Studio with the C++ desktop development workload.
- The project targets the Visual Studio `v142` toolset for its x64 configurations.
- GLFW headers, GLAD, and `stb_image` headers are included under `AirHockey/include`.
- The x64 configurations link the included `AirHockey/libs/glfw3.lib` and the Windows OpenGL system library.

## Build and run on Windows

1. Open `AirHockey.sln` in Visual Studio.
2. Select the `x64` platform and either `Debug` or `Release`.
3. Build and run the project displayed as `AirHockey` in Solution Explorer.
4. Set the debugger working directory to the project folder, `AirHockey`, so paths such as `assets/player.png` resolve.

The solution also lists Win32 configurations, but the repository's library configuration has only been prepared for x64. Use the x64 target.

## Repository layout

- `AirHockey/` — C++ source, Visual Studio project, headers, local libraries, and game assets.
- `AirHockey.sln` — Visual Studio solution.

A full Windows build and runtime test have not been performed in this Linux environment. The repository does not contain a `LICENSE` file, so it does not declare an open-source license.
