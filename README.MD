# 🐦 Flappy Bird Game

A console-based game inspired by **Flappy Bird**, developed in **C++** using **Object-Oriented Programming (OOP)** concepts. The game uses keyboard input, console graphics, file handling, and a leaderboard system. The bird moves vertically while pipes move horizontally. The player presses **spacebar** to keep the bird flying and avoid collisions.

---

## 📋 Table of Contents

- [Features](#features)
- [How to Play](#how-to-play)
- [Difficulty Levels](#difficulty-levels)
- [Technologies Used](#technologies-used)
- [Build Instructions](#build-instructions)
- [Project Structure](#project-structure)
- [OOP Design](#oop-design)
- [File Handling](#file-handling)
- [Flowcharts](#flowcharts)
- [Game Stages Explained](#game-stages-explained)
- [Conclusion](#conclusion)

---

## ✨ Features

- Console-based gameplay
- Menu-driven interface
- User login system
- Difficulty selection — Easy, Medium, Hard
- Bird movement using keyboard input
- Random pipe generation
- Collision detection
- Real-time score display
- Leaderboard using file handling (persists after program closes)
- Instructions screen
- Game Over and Victory screens
- Sound effects using `Beep()`

---

## 🎮 How to Play

| Key | Action |
|-----|--------|
| `SPACE` | Jump / Flap upward |
| `ESC` | Exit game |

- Enter your username when prompted
- Select a difficulty
- Press any key to start
- Avoid the pipes and screen boundaries
- Each pipe you pass increases your score by 1
- Reach **score 100** to win!

---

## ⚡ Difficulty Levels

| Level | Game Speed |
|-------|-----------|
| Easy | Slow (120ms delay) |
| Medium | Normal (100ms delay) |
| Hard | Fast (70ms delay) |

---

## 🛠️ Technologies Used

| Technology | Purpose |
|------------|---------|
| C++ | Main programming language |
| OOP — Classes & Objects + Encapsulation | Code structure and design |
| `windows.h` | Console cursor control & Sleep |
| `conio.h` | Keyboard input — `_getch()` / `_kbhit()` |
| File Handling | Save/load scores, reading/writing files |
| `ctime` | Random number generation |
| `Beep()` | Sound effects |
| Sorting Techniques | Leaderboard sorting |
| UML | System design |

### 🔧 Other Concepts Used
- Variables & Constants
- Conditional Statements
- Loops
- Functions
- Arrays & Strings

---

## 🏗️ Build Instructions

### 📌 Requirements
- Windows OS
- MinGW / g++ compiler

### ⚙️ Compile
```bash
g++ flappybird.cpp -o flappybird.exe
```

### ▶️ Run
```bash
flappybird.exe
```

> **Important:** Run in a classic **Command Prompt (CMD)**, not PowerShell or VS Code terminal, for correct display of colors and console graphics. Set console window width to at least **90 columns**.

---

## 📁 Project Structure
├── flappybird.cpp # Main source code
├── users.txt # Auto-generated leaderboard file
├── README.md
└── .gitignore

---

## 🧠 OOP Design

### 📦 Classes

#### `FlappyBirdGame` — Main Class
Controls everything in the game.

**Attributes (Data Members):**

| Attribute | Purpose |
|-----------|---------|
| `birdPos` | Vertical position of the bird |
| `pipePos[2]` | Horizontal position of pipes |
| `gapPos[2]` | Vertical gap position between pipes |
| `pipeFlag[2]` | Whether a pipe is currently active |
| `score` | Player's current score |
| `username` | Current player's name |
| `console` | Console handle for cursor control |
| `sleepTime` | Game speed based on difficulty |

**Methods (Member Functions):**

| Method | Purpose |
|--------|---------|
| `play()` | Starts the game loop |
| `drawBird()` | Draws the bird on screen |
| `eraseBird()` | Clears the bird from screen |
| `drawPipe()` | Draws pipes on screen |
| `erasePipe()` | Clears pipes from screen |
| `collision()` | Detects bird-pipe collision |
| `genPipe()` | Generates random pipe gap position |
| `updateScore()` | Updates and displays score |
| `gameOver()` | Shows game over screen |
| `victory()` | Shows victory screen |
| `gotoxy()` | Moves console cursor to position |
| `setCursor()` | Hides/shows console cursor |
| `chooseDifficulty()` | Difficulty selection screen |
| `drawBorder()` | Draws game border |
| `menu()` | Shows main menu |
| `instructions()` | Shows instructions screen |

#### `UserManager` — Score Management Class 👤

| Method | Purpose |
|--------|---------|
| `saveScore()` | Saves or updates player score in file |
| `showLeaderboard()` | Loads, sorts, and displays leaderboard |

### 🔗 UML Relationships
- **User** → interacts with → `FlappyBirdGame`
- **FlappyBirdGame** → saves/loads → `users.txt`
- **Game Logic** → controls → Bird & Pipes
- **Persistence** → handled by → File Handling
- **UI** → rendered via → Console Output

---

## 💾 File Handling

**File:** `users.txt`

| Stored Data | Description |
|-------------|-------------|
| Player name | Username entered at start |
| Highest score | Best score achieved by that player |

- Scores **remain saved** after the program closes
- If a player plays again and beats their score, it is **automatically updated**
- Leaderboard is **sorted in descending order** by score

---

## 📊 Flowcharts

### 🏠 Main Menu Flow

```mermaid
flowchart TD
    A([Start]) --> B[Show Main Menu]
    B --> C{User Choice}
    C -->|1| D[Start Game]
    C -->|2| E[Show Instructions]
    C -->|3| F[Show Leaderboard]
    C -->|4| G([Exit])
    D --> B
    E --> B
    F --> B
```

---

### 🎮 Game Flow

```mermaid
flowchart TD
    A([Start Game]) --> B[Enter Username]
    B --> C[Select Difficulty]
    C --> D[Initialize Bird & Pipes]
    D --> E[Press Any Key to Start]
    E --> F[Game Loop]
    F --> G{Key Pressed?}
    G -->|SPACE| H[Bird Jumps Up]
    G -->|ESC| I([Exit to Menu])
    G -->|No Key| J[Bird Falls Down]
    H --> K[Move Pipes Left]
    J --> K
    K --> L{Collision?}
    L -->|Yes| M[Game Over Screen]
    L -->|No| N{Bird out of bounds?}
    N -->|Yes| M
    N -->|No| O{Score >= 100?}
    O -->|Yes| P[Victory Screen]
    O -->|No| Q[Update Score Display]
    Q --> F
    M --> R[Save Score to File]
    P --> R
    R --> S([Return to Menu])
```

---

### 🏆 Leaderboard Flow

```mermaid
flowchart TD
    A([Save Score]) --> B[Open users.txt]
    B --> C{Player exists\nin file?}
    C -->|Yes| D{New score >\nold score?}
    D -->|Yes| E[Update score in file]
    D -->|No| F[Keep old score]
    C -->|No| G[Add new player & score]
    E --> H[Close file]
    F --> H
    G --> H
    H --> I([Done])

    J([Show Leaderboard]) --> K[Read all players from file]
    K --> L[Sort by score descending]
    L --> M[Display leaderboard table]
    M --> N([Return])
```

---

## 🖥️ Game Stages Explained

### 1. 🏠 Main Menu
Provides options to start the game, view instructions, see the leaderboard, or exit.

![Main Menu](screenshots/main_menu.png)

---

### 2. 🔐 User Login
The player enters a username before starting. This is used to track and save their score on the leaderboard.

![User Login](screenshots/login.png)

---

### 3. ⚡ Difficulty Selection
The player selects Easy, Medium, or Hard. Each difficulty changes the game speed by modifying the delay time.

![Difficulty Selection](screenshots/difficulty.png)

---

### 4. 🐦 Bird Movement
The bird moves **upward** on spacebar press and **downward** automatically due to simulated gravity (position increments each frame).

![Bird Movement](screenshots/bird_movement.png)

---

### 5. 🟩 Pipe Generation
Pipes appear **randomly** with a fixed gap and move from right to left, creating obstacles for the bird.

![Pipe Generation](screenshots/Pipe_generation.png)

---

### 6. 💥 Collision Detection
The game ends if the bird **hits a pipe** or reaches the **top/bottom boundary** of the screen.

![Collision Detection](screenshots/collision.png)

---

### 7. 🏅 Score System
Score increases by 1 each time the bird **passes a pipe** successfully. The score is displayed in real time during gameplay.

![Score System](screenshots/scoreboard.png)

---

### 8. 🏆 Leaderboard
Stores usernames and their highest scores in `users.txt`. If a player replays and scores higher, the previous score is updated. Scores are sorted and displayed in descending order.

![Leaderboard](screenshots/leaderboard.png)

---

### 9. 💀 Game Over / 🎉 Victory Screen
- If the bird hits an obstacle → **"GAME OVER"** screen is shown with the final score
- If the player reaches score 100 → **"CONGRATULATIONS"** victory screen is shown
- In both cases the score is saved to the leaderboard

![Game Over](screenshots/game_over.png)

![Victory](screenshots/victory.png)

---

## ✅ Conclusion

This project successfully demonstrates the practical application of **Object-Oriented Programming (OOP)** concepts using C++. The game integrates real-time logic, keyboard handling, console graphics, and file handling to create an interactive and engaging console-based application. It meets its objectives and improves understanding of game development fundamentals and system design.

> ⚠️ This project was developed for **educational purposes only** as part of a university coursework.
