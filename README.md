# SFML C++ Game Project

A simple 2D game built with C++ and SFML (Simple and Fast Multimedia Library).

## Features

- Entity Component System (ECS) architecture
- Player movement and controls
- Enemy spawning and AI
- Bullet shooting mechanics
- Collision detection
- Score tracking
- Vector math utilities

## Project Structure

- `First Game/` - Main game source code
  - `main.cpp` - Entry point
  - `Game.cpp/h` - Main game logic
  - `Entity.cpp/h` - Entity class
  - `EntityManager.cpp/h` - Entity management
  - `Vec2.cpp/h` - 2D vector math
  - `Components.h` - Component definitions
  - `config.txt` - Game configuration

- `other/` - External dependencies and resources
  - `SFML-3.0.0/` - SFML library
  - `codes/` - Game assets (fonts, images, sounds)

## Building and Running

### Prerequisites

- GCC compiler
- SFML 3.0.0 library

### Compilation

```bash
cd "First Game"
g++ -c main.cpp Game.cpp Entity.cpp EntityManager.cpp Vec2.cpp -I../other/SFML-3.0.0/SFML/include
g++ main.o Game.o Entity.o EntityManager.o Vec2.o -o game-app -L../other/SFML-3.0.0/SFML/lib -lsfml-graphics -lsfml-window -lsfml-system -lsfml-audio
export LD_LIBRARY_PATH=../other/SFML-3.0.0/SFML/lib && ./game-app
```

## Controls

- Arrow keys or WASD for player movement
- Space or mouse click to shoot
- ESC to exit

## Dependencies

- SFML 3.0.0 (included in project)
- C++17 compatible compiler

## License

This project is for educational purposes.
