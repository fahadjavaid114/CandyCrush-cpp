# Candy Crush — C++ Console Game

**Live demo:** [https://onlinegdb.com/KUtOecS5_](https://onlinegdb.com/KUtOecS5_)

A match-three puzzle game developed as a Programming Fundamentals course project by Fahad Javaid and M. Saad. It recreates the core candy-swapping experience in a text terminal using colored symbols, two difficulty levels, a countdown, score targets, and a local score history.

> This is an independent educational recreation, not an official Candy Crush product. No original commercial game assets are included.

## Play online

[Run Candy Crush on OnlineGDB](https://onlinegdb.com/KUtOecS5_). Click **Run**, maximize the interactive console for the colored board, enter a nickname, choose **1** (Play Game), then select a difficulty. Enter each row and column at its prompt. The share link is configured not to expire; no account is required for visitors. The single-file demo combines the existing C++ source and board header without changing gameplay. Local score-file persistence across online runs is not guaranteed.

## Features

| Mode | Board | Candy types | Moves | Time | Score to win |
| --- | ---: | ---: | ---: | ---: | ---: |
| Easy | 8 × 8 | 5 | 15 | 60 s | 70 |
| Hard | 10 × 10 | 7 | 15 | 40 s | 125 |

- ANSI-colored candy symbols and one-based row/column coordinates.
- Adjacent horizontal/vertical swaps, including moves that do not form a match.
- Matches of three in rows or columns (+10), three on either diagonal (+20), and L-shaped groups of five (+25 bonus). Overlapping patterns are counted.
- Remove all matched candies, compact each column and refill empty positions after a matching move.
- Instructions, credits and locally saved score records.

## Local run setup

Clone the repository (or download its ZIP and open the extracted folder):

```sh
git clone https://github.com/fahadjavaid114/CandyCrush-cpp.git
cd CandyCrush-cpp
```

A C++11-or-later compiler is required. No external C++ libraries are needed.

### Linux or macOS (GNU Make / compatible compiler)

```sh
make
./build/candycrush
```

Or compile directly:

```sh
g++ -std=c++11 -O2 -Wall -Wextra src/main.cpp -o candycrush
./candycrush
```

### Windows (MinGW-w64 / g++)

In a terminal with g++ on PATH:

```powershell
g++ -std=c++11 -O2 -Wall -Wextra src/main.cpp -o candycrush.exe
.\candycrush.exe
```

Use a terminal that supports ANSI escape sequences, such as Windows Terminal. The recovered version was built and tested on Linux; the Windows command is provided for convenience and was not independently tested on a Windows compiler.

## Play

1. Enter a display name, select **Play Game**, then Easy or Hard.
2. Enter the row and column for the first candy and then the row and column for an adjacent candy. Example: row 2, column 3, followed by row 2, column 4.
3. Each attempt uses a move. An out-of-bounds or nonadjacent swap is rejected.
4. Reach the displayed target before the timer or moves run out.
5. Choose **Score** from the main menu to view saved score records, if any.

The timer is checked before and after coordinate entry; this deliberately retains the blocking terminal input design. The program does not terminate while waiting for keystrokes. Scores are appended to `topScorers.txt` in the current working directory (ignored by Git); the menu shows recorded scores, not a sorted ranking.

## Source layout

```
src/
  main.cpp          Original gameplay and terminal menus, with focused fixes
  board.hpp         Bounded pattern detection, gravity and coordinate checks
tests/
  board_tests.cpp   Deterministic board test cases
  smoke.py          Real executable smoke tests using synthetic input
Makefile            Build and test targets
```

## Tests

```sh
make test
```

The test target builds the program with warnings enabled, exercises the board algorithms and launches the actual terminal entry point to test exit, instructions, credits, invalid input and both mode menus. The Python smoke test uses temporary directories and synthetic players; no personal score files are needed.

## Project provenance and maintenance

The original coursework was recovered from its submitted source document. This repository retains the original C++ console design. The post-recovery maintenance commits address out-of-bounds board reads, coordinate input handling, pattern removal, gravity and terminal portability; they are not historical coursework commits. Rules and limitations are explained in [Game mechanics](docs/game-mechanics.md).
