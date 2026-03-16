# LIFE

rules

- The immediate neighbors of a cell are those cells occupying the eight horizontally, vertically, and diagonally adjacent cells.
- If a LIFE cell has fewer than two immediate neighbors, it dies of loneliness. If a LIFE cell has more than three immediate neighbors, it dies of overcrowding.
- If an empty square has exactly three LIFE cells as immediate neighbors, a new cell is born in the square.
- Births and deaths all take place exactly at the change of generations. Thus a dying cell may help birth a new one, but a newborn cell may not resurrect a dying cell, nor may one dying cell stave off death for another by lowering the local population density.

optimizations:
memcpy all the matrix instead of copying each item one by one
10 fps checking all cells neighbours gonna try making a list to check only cells alive
LinkedList were not that good of an idea since malloc on each Node slows down with many alive
Added a visited array to help neighbours check
memset was KILLING performance jesus

thoughts:
very useful to use this as an offset for a matrix
return (y * WIDTH + x);

