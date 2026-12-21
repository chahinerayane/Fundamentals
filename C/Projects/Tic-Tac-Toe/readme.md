# CLI Tic-Tac-Toe in C

A command-line Tic-Tac-Toe game written in C, featuring randomized turn order, a computer opponent, input validation, and win/draw detection.

## Features

- **Symbol Selection:** Choose to play as `X` or `O`.
- **Randomized Turn Order:** Randomly determines whether the player or computer starts.
- **Computer Opponent:** The computer randomly selects an available position on the board.
- **Input Validation:**
  - Validates user input using `scanf()` return values.
  - Checks row and column boundaries before accessing the board.
  - Prevents placing symbols in occupied positions.
  - Handles invalid input and end-of-input conditions.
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

The Makefile uses GCC with C11 and warning flags:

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
4. When it is your turn, enter your coordinates as:

   ```text
   row column
   ```

5. Coordinates range from `0` to `2`.

**Example:**

```text
You're turn X && Y : 0 2
```

This places your symbol in the top-right square.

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
- Game logic and state management

---

**Status:** Completed