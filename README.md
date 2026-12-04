# 🎮 2D Platformer (Zancle)

A tile-based platformer game built in C++ with Zancle, a fork of the SFML graphics library that can also run in the browser (WebAssembly). The original SFML 2 version is on the `main` branch.

The goal of the game is for the player to reach the portal associated with each level. There are five levels to the game, each containing challenges such as enemy entities or lava. The player must beat all five in order to win the game. 

If the player dies, it restarts at the beginning of the level. The player has an infinite amount of tries.

## Features 🎯
- Player Movement 🏃
- Moving Platforms🚦
- Enemy Entities ⚔️
- Lava 🔥
- Tiled Background 🗺️
- Pixel Art 🎨
- End Portal 🚪

## Installation 🚀

### 1. Dependencies
- C++ IDE or Editor
- C++23 compiler
- CMake 3.30+
- Zancle (downloaded automatically by CMake, so the first configure needs internet)
- Emscripten, only for the web build (macOS: `brew install emscripten`)

### 2. Clone
To clone the repository, run the following commands  
```git clone https://github.com/your-username/Platformer.git```
```cd Platformer```

### 3. Open
Select the file in your chosen IDE or Editor 

## Web build 🌐
Zancle's rendering needs OpenGL ES 3.1 features, so the supported way to run this version is in the browser:

```
./scripts/build_web.sh
```

This builds with Emscripten and copies the result into `docs/`. To publish it, commit `docs/` and in the GitHub repository go to Settings → Pages → Build and deployment, choose "Deploy from a branch", and select the branch and the `/docs` folder. To try it locally first, run `emrun docs/index.html`.

## Tools 🛠️
- C++ 
- Zancle
- CMake 
- Emscripten

## Credits 📖
Pixel Art: https://ansimuz.itch.io/sunny-land-pixel-game-art

Game created by [Eric Ye](https://github.com/eriicye)