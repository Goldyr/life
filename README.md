# LIFE

rules

- The immediate neighbors of a cell are those cells occupying the eight horizontally, vertically, and diagonally adjacent cells.
- If a LIFE cell has fewer than two immediate neighbors, it dies of loneliness. If a LIFE cell has more than three immediate neighbors, it dies of overcrowding.
- If an empty square has exactly three LIFE cells as immediate neighbors, a new cell is born in the square.
- Births and deaths all take place exactly at the change of generations. Thus a dying cell may help birth a new one, but a newborn cell may not resurrect a dying cell, nor may one dying cell stave off death for another by lowering the local population density.

optimizations:
memcpy all the matrix instead of copying each item one by one
just coloring alive cells

thoughts:
The cells need to know the amount of neighbours but only if there is 2 || 3 if dead or > 3 if alive
Corners are not check correctly
Read a write about a different game about cells where he used a CANDIDATES for updates(maybe throw neighbours of alive cells into a candidate hashmap?)


SETTINGS:
-1:

    future_cells[250][250] = true;
    future_cells[251][250] = true;
    future_cells[252][250] = true;
    future_cells[253][250] = true;
    future_cells[254][250] = true;

    future_cells[256][250] = true;
    future_cells[257][250] = true;
    future_cells[258][250] = true;
    future_cells[259][250] = true;
    future_cells[260][250] = true;

    future_cells[260][250] = true;
    future_cells[261][250] = true;
    future_cells[262][250] = true;
    future_cells[263][250] = true;
    future_cells[264][250] = true;

-2.

    future_cells[250][250] = true;
    future_cells[250][251] = true;
    future_cells[250][252] = true;
    future_cells[251][250] = true;
    future_cells[251][251] = true;
    future_cells[251][252] = true;
    future_cells[252][250] = true;
    future_cells[252][251] = true;
    future_cells[252][252] = true;

    future_cells[254][250] = true;
    future_cells[254][251] = true;
    future_cells[254][252] = true;
    future_cells[255][250] = true;
    future_cells[255][251] = true;
    future_cells[255][252] = true;
    future_cells[256][250] = true;
    future_cells[256][251] = true;
    future_cells[256][252] = true;


    future_cells[258][250] = true;
    future_cells[258][251] = true;
    future_cells[258][252] = true;
    future_cells[259][250] = true;
    future_cells[259][251] = true;
    future_cells[259][252] = true;
    future_cells[260][250] = true;
    future_cells[260][251] = true;
    future_cells[260][252] = true;
