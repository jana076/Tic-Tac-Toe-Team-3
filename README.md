# Tic-Tac-Toe (X-O) Game - C++ OOP (Project 5)

A Tic-Tac-Toe (X-O) game written in *C++* using Object-Oriented Programming concepts (**Abstract Classes, Inheritance, Polymorphism, Encapsulation, Recursion/Minimax, and Manual Dynamic Memory Management**).

---

## Game Modes
1. **Player vs Player (PvP):** Two human players take turns (`X` always moves first).
2. **Player vs Computer (Easy):** Plays against an AI that chooses a random empty cell.
3. **Player vs Computer (Hard):** Plays against an unbeatable AI powered by the **Minimax** algorithm.

---

## Project Architecture
All source code is kept in a **single file** (`tictactoe.cpp`) using only the C++ Standard Template Library (STL):

- **`Difficulty` (enum):** `EASY`, `HARD`
- **`Board`:** Manages the `size x size` grid (default `3x3`), move validation, win/draw detection, and display formatting.
- **`Player` (Abstract Base Class):** Holds `name` and `symbol`, declares pure virtual `getMove()` and a `virtual ~Player()` destructor.
- **`HumanPlayer`:** Inherits from `Player`; reads keyboard input safely (`getline` + `istringstream`) and converts 1-based input to 0-based indices.
- **`AIPlayer`:** Inherits from `Player`; implements `getRandomMove()` (Easy) and `getBestMove()` using recursive `minimax()` (Hard).
- **`Game`:** Controls the main menu, player setup, turn loop, end-of-game detection, replay prompts, and memory cleanup.

---

## Team 3 
| Role | Member | Responsibility |
| :--- | :--- | :--- |
| **Team Leader** | Jana Mohamed Mahmoud | `Game` class, core loop, memory management & integration |
| **Member** | Mariam Galal Helmy | `Board` class & display formatting |
| **Member** | Seif El-Din Ahmed | `Player`, `HumanPlayer` & input validation |
| **Member** | Eithar Adel Fathy | `AIPlayer` (Easy & Minimax) & `RUN_TESTS` verification |

---

## Build & Run

### 1. Compile and Run the Game
```bash
g++ -std=c++11 -Wall -Wextra tictactoe.cpp -o ttt
./ttt
