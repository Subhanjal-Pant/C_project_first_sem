# Tic-Tac-Toe: Procedural Logic & Game AI in C

A comprehensive implementation of Tic-Tac-Toe featuring single-player (vs. AI) and two-player modes. Developed during my first semester of Mechanical Engineering, this project served as my introduction to computational logic and structured programming.

## 🚀 The "First Principles" Journey
This project represents my first encounter with the fascinating world of programming. Moving away from pre-built solutions, I focused on building the game's internal logic from scratch.

* **700+ Lines of C Code:** Written entirely using standard libraries (`stdio.h`, `stdlib.h`, `time.h`).
* **Modular Architecture:** The system coordinates over 15 distinct functions to manage game states, board rendering, and move validation.
* **Manual Debugging:** This project was my primary training ground for systematic debugging, teaching me to trace logic flows and handle edge cases manually.

## 🧠 Technical Highlights

### 1. "Childish AI" (Heuristic Decision Making)
Instead of purely random moves, I implemented a `childishAI()` function. It uses a heuristic approach to:
* **Identify Winning Moves:** Checks rows, columns, and diagonals to complete a line of 'O's.
* **Defensive Play:** Actively blocks the player ('X') from completing a winning line.
* **Fallback Logic:** Reverts to a randomized `Computer_move()` if no immediate threats or wins are detected.

### 2. State Management & Validation
* **Modular Marking System:** Discrete functions for `playerMark` and `computer_mark` ensure high cohesion.
* **Input Robustness:** Uses a custom validation loop to prevent overwriting existing moves and handle invalid coordinate inputs.
* **Performance Tracking:** Implemented time-based scoring using <time.h> and difftime to measure and record game duration for the leaderboard.
* **File I/O:** Features a persistent scoring system that records player names and completion times (using `difftime`) to a local `Record.txt` file.

## 🛠️ How to Play
1. **Compile:** Use any C compiler (e.g., GCC):
   ```bash
   gcc tic_tac_toe.c -o tictactoe
2. **Run:**
    ./tictactoe
3. **Controls:** Use the numpad-style mapping (1-9) to place your mark on the board.

## ⚠️ Compatibility Note
This project was developed in a **Windows environment** and utilizes legacy C headers:
* **Header:** `<conio.h>` is used for console input/output.
* **System Calls:** `system("cls")` is used for screen refreshing.

**Recommended Setup:** To compile and run this code, it is recommended to use a **MinGW-based compiler** (like GCC for Windows) or an IDE like **Code::Blocks** or **Dev-C++**. If you are on Linux or macOS, some functions may not execute as intended without local modifications.