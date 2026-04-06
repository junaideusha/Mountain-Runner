# Mountain Runner

Mountain Runner is a 2D endless runner game developed in **C++** using **OpenGL** and **FreeGLUT**. The game features a side-scrolling mountain environment where the player must avoid obstacles, collect coins, and survive through multiple levels.

## Features

- Intro screen with instructions
- Jump and slide controls
- Score tracking system
- Multiple game levels
- Coins and obstacle collision system
- Day and night transition effect
- Sound effects for gameplay events
- Restart option after game over

## Gameplay Controls

- **Space** → Start the game
- **J** → Jump
- **S** → Slide
- **R** → Restart after game over

## Level Progression

- **Level 1** → Ground obstacles and coins
- **Level 2** → Flying rocks
- **Level 3** → Birds and moving obstacles

## Technologies Used

- C++
- OpenGL
- FreeGLUT
- Code::Blocks
- MinGW/GCC
- Windows PlaySound API

## Project Structure

```text
mountain_runner/
├── main.cpp
├── mountain_runner.cbp
├── mountain_runner.depend
├── mountain_runner.layout
├── bin/Debug/
│   ├── background.wav
│   ├── coin_claim.wav
│   ├── jump.wav
│   ├── roar.wav
│   ├── slide.wav
│   └── mountain_runner.exe
└── obj/Debug/
    └── main.o