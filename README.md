# SFML C++ Geometry Wars Style Game

A 2D arcade-style shooter game built with C++ and SFML (Simple and Fast Multimedia Library) featuring an Entity Component System architecture.

## 🎮 Game Features

- **Entity Component System (ECS)** - Clean, modular game architecture
- **Player Movement** - Smooth WASD/Arrow key controls
- **Dynamic Enemy Spawning** - Enemies spawn at intervals with random properties
- **Shooting Mechanics** - Bullet system with mouse aiming
- **Enemy Fragmentation** - Large enemies break into smaller ones when destroyed
- **Collision Detection** - Circle-based collision system
- **Score System** - Points for destroying enemies
- **Configurable Gameplay** - Easy-to-modify game parameters via config file

## 🏗️ Architecture

### Core Classes

- **`Vec2`** - 2D vector math with operator overloading
- **`Entity`** - Game object with unique ID and tag system
- **`EntityManager`** - Handles entity creation, storage, and cleanup
- **`Game`** - Main game loop and system coordination

### Component System

- **`CTransform`** - Position, velocity, and rotation
- **`CShape`** - Visual representation (SFML CircleShape)
- **`CCollision`** - Collision radius for physics
- **`CInput`** - Input state tracking
- **`CScore`** - Score values for entities
- **`CLifespan`** - Entity lifetime management

### Game Systems

- **Movement System** - Updates entity positions
- **Input System** - Handles player controls
- **Collision System** - Manages entity interactions
- **Rendering System** - Draws all entities
- **Enemy Spawner** - Creates enemies at intervals
- **Lifespan System** - Removes expired entities

## 📁 Project Structure

```
GAME/
├── First Game/           # Main game source code
│   ├── main.cpp         # Entry point
│   ├── Game.cpp/h       # Main game class and logic
│   ├── Entity.cpp/h     # Entity class implementation
│   ├── EntityManager.cpp/h  # Entity management system
│   ├── Vec2.cpp/h       # 2D vector mathematics
│   ├── Components.h     # Component definitions
│   └── config.txt       # Game configuration parameters
├── other/
│   ├── SFML-3.0.0/     # SFML library files
│   └── codes/          # Game assets (fonts, images, sounds)
└── README.md           # This file
```

## 🛠️ Building and Running

### Prerequisites

- **GCC Compiler** (C++17 compatible)
- **SFML 3.0.0** (included in project)
- **Linux/Unix environment**

### Compilation Steps

1. **Navigate to the game directory:**
   ```bash
   cd "First Game"
   ```

2. **Compile source files:**
   ```bash
   g++ -c main.cpp Game.cpp Entity.cpp EntityManager.cpp Vec2.cpp \
       -I../other/SFML-3.0.0/SFML/include
   ```

3. **Link and create executable:**
   ```bash
   g++ main.o Game.o Entity.o EntityManager.o Vec2.o -o game-app \
       -L../other/SFML-3.0.0/SFML/lib \
       -lsfml-graphics -lsfml-window -lsfml-system -lsfml-audio
   ```

4. **Run the game:**
   ```bash
   export LD_LIBRARY_PATH=../other/SFML-3.0.0/SFML/lib && ./game-app
   ```

### Quick Build Script

You can also use the compilation commands from `other/compilation config.txt` with corrected paths.

## 🎮 Game Controls

- **Movement:** WASD keys or Arrow keys
- **Shoot:** Left mouse button (aims toward cursor)
- **Exit:** ESC key or close window

## ⚙️ Configuration

The game behavior can be customized by modifying `config.txt`:

```
Player   [SR] [CR] [R] [G] [B] [OR] [OG] [OB] [OT] [V] [Speed]
Enemy    [SR] [CR] [R] [G] [B] [OR] [OG] [OB] [OT] [VMIN] [VMAX] [L] [SI] [SMIN] [SMAX]
Bullet   [SR] [CR] [R] [G] [B] [OR] [OG] [OB] [OT] [V] [Speed] [L]
```

Where:
- **SR/CR** = Shape/Collision Radius
- **R/G/B** = Fill Color (RGB)
- **OR/OG/OB** = Outline Color (RGB)
- **OT** = Outline Thickness
- **V** = Vertices (for shape)
- **L** = Lifespan
- **SI** = Spawn Interval

## 🔧 Technical Details

- **Language:** C++17
- **Graphics Library:** SFML 3.0.0
- **Architecture Pattern:** Entity Component System
- **Build System:** GCC with manual compilation
- **Platform:** Linux (tested on Ubuntu/Debian)

## 🎯 Gameplay Mechanics

1. **Player** moves around the screen and can shoot bullets
2. **Enemies** spawn randomly with different sizes and vertex counts
3. **Bullets** travel in straight lines and disappear after a set lifespan
4. **Collisions** between bullets and enemies destroy both entities
5. **Large enemies** fragment into smaller pieces when destroyed
6. **Score** increases based on enemy size and type destroyed

## 🚀 Future Enhancements

- Power-ups and special weapons
- Multiple enemy types
- Background music and sound effects
- High score persistence
- Particle effects
- Multiple levels/waves

## 📝 License

This project is for educational purposes and demonstrates game development concepts using C++ and SFML.

## 🤝 Contributing

Feel free to fork this project and submit pull requests for improvements or bug fixes!
