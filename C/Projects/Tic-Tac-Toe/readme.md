# CLI Tic-Tac-Toe in C

A command-line Tic-Tac-Toe game written in C, featuring a computer opponent, randomized turn order, and interactive board placement.

## Features

- **Symbol Selection:** Choose to play as `X` or `O`.
- **Randomized Turn Order:** Randomly determines whether the player or computer starts.
- **Computer Opponent:** The computer randomly selects an available position on the board.
- **Board Placement:** Enter a number from `1` to `9` to select your position.
- **Input Validation:** Checks placement values and prevents selecting occupied positions.
- **Win Detection:** Checks all rows, columns, and both diagonals.
- **Draw Detection:** Detects when all nine positions are occupied without a winner.

## Project Structure

```text
.
├── main.c      # Game logic, computer opponent, and input validation
├── makefile    # Build and cleanup automation
└── README.md   # Project documentation
```

## Build & Run

Compile and launch the game using:

```bash
make play
```

The Makefile uses GCC with the following flags:

```bash
-std=c11 -Wall -Wextra -Wpedantic
```

## Clean

Remove the compiled executable:

```bash
make clean
```

## How to Play

1. Run the game using `make play`.
2. Choose your symbol (`X` or `O`).
3. The starting player is selected randomly.
4. When it is your turn, enter a number from `1` to `9` to select a position.

### Board Positions

```text
 1 | 2 | 3
---+---+---
 4 | 5 | 6
---+---+---
 7 | 8 | 9
```

**Example:**

Entering `5` places your symbol in the center of the board.

5. The computer then makes its move.
6. Continue playing until either the player or computer wins, or the board is full.

## Technologies

- C
- GCC
- Make
- Standard C Library
- Linux / Unix environment

## Learning Objectives

- 2D arrays
- Functions and pointers
- Boolean logic
- Conditional statements and loops
- Input validation
- Random number generation
- Integer division and modulo
- Game logic and state management

---

**Status:** Completed