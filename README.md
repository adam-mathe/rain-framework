# 🌧️rain-framework

A very early-stage C++ / OpenGL 4.1 cross-platform 2D game engine

## Current Milestones
- Window and OpenGL context initialization (`rain.hpp`)
- Independently derived and implemented scale, translation, and orthographic projection matrices (`linear.hpp`) from scratch with no external math libraries

## Roadmap
- Delta time integration
- Texture/resource management via `rain.hpp`
- Input handling
- 3D support

## Build & Run
### Requirements
- Run from the project root
- C++ Compiler with C++17
### macOS
```sh
./make.sh
./main
```
### Windows
```sh
./winmake.sh
./main
```
