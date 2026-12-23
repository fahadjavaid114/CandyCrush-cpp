# Game mechanics and implementation notes

The original implementation uses global character arrays for the two board sizes, procedural game-controller functions, and separate displays for the two difficulty modes. The maintained version preserves that structure while sharing the safety-critical board routines.

## Pattern processing

For each non-empty cell, the scanner checks four bounded directions (horizontal, vertical, and both diagonal slopes) and the four possible L-shaped orientations. The score covers each distinct overlapping window and L-shaped bonus, and a Boolean mask identifies which participating candies to remove. This avoids mutating the board while matches are still being compared.

After clearing, gravity scans each column from bottom to top and compacts non-empty cells downward. Empty entries above are refilled using the selected mode's candy symbols.

The initial board generator retries until there are no immediately formed matches. This is a basic random generator, not a guarantee that every generated board contains a legal scoring move. Refilling is processed once per matching move; the original educational game is not a full implementation of every commercial match-three mechanic.

## Scope of recovery

The recovered first revision contains the original source text from the course submission, excluding its document cover and screenshots. Subsequent commits replace Windows-specific shell operations with portable terminal functions and correct unsafe array accesses on both boards. The original document is kept separate from the repository; no student roll IDs, submission screenshots, local score files, or course instructor details are included.

The program remains intentionally small and procedural to reflect its Programming Fundamentals origins.
