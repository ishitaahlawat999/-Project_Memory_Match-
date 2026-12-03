# Memory Match – FOCP Mini Project

## Project title
**Memory Match: A Console-Based Card Matching Game in C**

## Team members
- Member 1: [Ishita Ahlawat] – [26CSU265]
- Member 2: [Aanya Arya] – [26CSU273]
- Member 3: [Nischay] – [26CSU272]


## Description
Memory Match is a console-based memory game developed in the C programming language. The game displays a 4 × 4 board containing eight pairs of matching letters. The player reveals two cards per turn by entering their row and column. If the letters match, they remain visible; otherwise, they are hidden again. The objective is to find all eight pairs in as few moves as possible.

## Features
- Menu-driven interface with Start Game, How to Play and Exit options.
- Random shuffling of the cards at the beginning of each game.
- 4 × 4 game board with eight matching pairs.
- Input validation for menu choices and card coordinates.
- Move counter and matched-pair progress.
- Play-again option after completing a game.
- User-defined functions for modular and readable code.


## Compile and run

### macOS
```bash
gcc -std=c11 -Wall -Wextra -pedantic memory_match.c -o memory_match
./memory_match
```

### Windows
```bash
gcc -std=c11 -Wall -Wextra -pedantic memory_match.c -o memory_match.exe
memory_match.exe
```



## Concepts used
- Variables, constants and data types
- One-dimensional and two-dimensional arrays
- Loops and conditional statements
- User-defined functions and function parameters
- Pointers for returning coordinate values
- Random number generation using `rand()`, `srand()` and `time()`
- Input handling using `fgets()` and `sscanf()`
- Preprocessor directives

