# Antimatter Maze Game in C

A console-based maze game developed in the C programming language.

The player navigates through different maps, collects subatomic particles, creates antihydrogen, avoids black holes, and tries to reach the exit before the time runs out.

The application also includes user registration, login, manual and automatic game modes, and a scoreboard system.

## Features

- User registration and login system
- Manual game mode
- Automatic game mode
- Multiple predefined maps
- Custom map support
- Subatomic particle collection
- Particle and antiparticle annihilation
- Antihydrogen calculation
- Time-limited gameplay
- Score calculation
- Top-five scoreboard
- File-based user and score storage
- Console-based menu system

## Game Elements

- `X` — Player
- `G` — Starting position
- `C` — Exit
- `K` — Black hole
- `1` — Wall
- `0` — Empty path
- `P` and `p` — Proton and antiproton
- `E` and `e` — Positron and electron

## Technologies Used

- C Programming Language
- Standard C Libraries
- File Handling
- Dynamic Memory Allocation
- Structures
- Two-Dimensional Arrays
- Random Number Generation
- Console Input and Output

## Project Files

```text
antimatter-maze-game-c/
├── main.c
├── harita1.txt
├── harita2.txt
├── harita3.txt
└── README.md
```

## How to Run Using Dev-C++

1. Download the repository.
2. Keep `main.c` and all map files in the same folder.
3. Open `main.c` in Dev-C++.
4. Click **Compile & Run**.
5. Create an account or log in.
6. Select a game mode and map.

## How to Compile Using GCC

```bash
gcc main.c -o antimatter-maze
```

## How to Run on Windows

```bash
antimatter-maze.exe
```

Keep these files in the same folder as the executable:

```text
harita1.txt
harita2.txt
harita3.txt
```

## Game Objective

1. Select a predefined map or load a custom map.
2. Move through the maze using the arrow keys.
3. Collect particles and antiparticles.
4. Avoid walls and black holes.
5. Produce as much antihydrogen as possible.
6. Reach the exit before the time expires.
7. Achieve a high score and enter the scoreboard.

## Data Files

The application automatically creates these files while running:

- `users.dat` — Stores registered users
- `scores.dat` — Stores player scores

These files should not be uploaded to GitHub because they contain local user data.

## Author

**Ali Hasanli**  
Computer Engineering Student
