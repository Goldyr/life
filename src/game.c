#include "raylib.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 640
#define HEIGHT 360

// #define WIDTH 1920
// #define HEIGHT 1080

#define FRAMERATE 30

// row centric
#define OFFSET(x, y) (((y) * WIDTH) + (x))

void checkNeighbourNeighbours(bool *cells, bool *future_cells, int i, int j);
int neighboursAlive(bool *cells, bool *future_cells, int i, int j,
                    bool deep_search);
void colorCells(bool *cells);

// NOTE: RULES
//- If a LIFE cell has fewer than two immediate neighbors, it dies
// of
// loneliness.
//- If a LIFE cell has more than three immediate neighbors, it dies
// of
// overcrowding.
//- If an empty square has exactly three LIFE cells as immediate
// neighbors, a new cell is born in the square.
//- Births and deaths all take place exactly at the change of
// generations. Thus a dying cell may help birth a new one, but a
// newborn cell may not resurrect a dying cell, nor may one dying
// cell stave off death for another by lowering the local population
// density.

void colorCells(bool *cells) {
    ClearBackground(BLACK);
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            if (cells[OFFSET(i, j)] == true) {
                DrawPixel(i, j, GREEN);
            }
        }
    }
}

int neighboursAlive(bool *cells, bool *future_cells, int i, int j,
                    bool deep_search) {
    // 7 8 9
    // 4 x 6
    // 1 2 3
    int neighbours_alive = 0;

    // 4 6
    if (i > 0) {
        if (cells[OFFSET(i - 1, j)] == true) {
            neighbours_alive++;
        } else if (deep_search == true) {
            checkNeighbourNeighbours(cells, future_cells, i - 1, j);
        }
    }
    if (i < WIDTH - 1) {
        if (cells[OFFSET(i + 1, j)] == true) {
            neighbours_alive++;
        } else if (deep_search == true) {
            checkNeighbourNeighbours(cells, future_cells, i + 1, j);
        }
    }

    // 2 8
    if (j < HEIGHT - 1) {
        if (cells[OFFSET(i, j + 1)] == true) {
            neighbours_alive++;
        } else if (deep_search == true) {
            checkNeighbourNeighbours(cells, future_cells, i, j + 1);
        }
    }

    if (j > 0) {
        if (cells[OFFSET(i, j - 1)] == true) {
            neighbours_alive++;
        } else if (deep_search == true) {
            checkNeighbourNeighbours(cells, future_cells, i, j - 1);
        }
    }

    // 1 3
    if ((i > 0) && (j > 0)) {
        if (cells[OFFSET(i - 1, j - 1)] == true) {
            neighbours_alive++;
        } else if (deep_search == true) {
            checkNeighbourNeighbours(cells, future_cells, i - 1, j - 1);
        }
    }

    if ((i < WIDTH - 1) && (j > 0)) {
        if (cells[OFFSET(i + 1, j - 1)] == true) {
            neighbours_alive++;
        } else if (deep_search == true) {
            checkNeighbourNeighbours(cells, future_cells, i + 1, j - 1);
        }
    }

    // 7 9
    if ((i > 0) && (j < HEIGHT - 1)) {
        if (cells[OFFSET(i - 1, j + 1)] == true) {
            neighbours_alive++;
        } else if (deep_search == true) {
            checkNeighbourNeighbours(cells, future_cells, i - 1, j + 1);
        }
    }

    if ((i < WIDTH - 1) && (j < HEIGHT - 1)) {
        if (cells[OFFSET(i + 1, j + 1)] == true) {
            neighbours_alive++;
        } else if (deep_search == true) {
            checkNeighbourNeighbours(cells, future_cells, i + 1, j + 1);
        }
    }

    return neighbours_alive;
}

void checkNeighbourNeighbours(bool *cells, bool *future_cells, int i, int j) {
    int neighbours_neighbours_alive =
        neighboursAlive(cells, future_cells, i, j, false);
    if (neighbours_neighbours_alive == 3 || neighbours_neighbours_alive == 2) {
        // Born
        future_cells[OFFSET(i, j)] = true;
    }
}

int main(void) {
    // Initialization
    InitWindow(WIDTH, HEIGHT, "Game of life");

    bool *cells = (bool *)calloc(WIDTH * HEIGHT, sizeof(bool));
    bool *future_cells = (bool *)calloc(WIDTH * HEIGHT, sizeof(bool));

    int mid_x = WIDTH / 2;
    int mid_y = HEIGHT / 2;

    // future_cells[OFFSET(mid_x, mid_y)] = true;
    // future_cells[OFFSET(mid_x, mid_y - 2)] = true;
    // future_cells[OFFSET(mid_x - 1, mid_y - 2)] = true;
    // future_cells[OFFSET(mid_x - 1, mid_y - 1)] = true;
    // future_cells[OFFSET(mid_x - 1, mid_y)] = true;

    // pulse
    // future_cells[OFFSET(253, 253)] = true;
    // future_cells[OFFSET(254, 253)] = true;
    // future_cells[OFFSET(255, 253)] = true;

    // block
    future_cells[OFFSET(mid_x, mid_y)] = true;
    future_cells[OFFSET(mid_x + 1, mid_y)] = true;
    future_cells[OFFSET(mid_x, mid_y + 1)] = true;
    future_cells[OFFSET(mid_x + 1, mid_y + 1)] = true;

    SetTargetFPS(FRAMERATE);

    while (!WindowShouldClose()) // Detect window close button or ESC key
    {
        BeginDrawing();
        colorCells(cells);
        for (int i = 0; i < WIDTH; i++) {
            for (int j = 0; j < HEIGHT; j++) {
                if (cells[OFFSET(i, j)] == true) {
                    int neighbours_alive =
                        neighboursAlive(cells, future_cells, i, j, true);
                    if (neighbours_alive < 2) {
                        // Loneliness
                        future_cells[OFFSET(i, j)] = false;
                    } else if (neighbours_alive > 3) {
                        // Overcrowd
                        future_cells[OFFSET(i, j)] = false;
                    }
                }
            }
        }
        EndDrawing();

        bool *temp = cells;
        cells = future_cells;
        future_cells = temp;
        memset(future_cells, 0, WIDTH * HEIGHT * sizeof(bool));
    }

    // De-Initialization
    free(cells);
    free(future_cells);
    CloseWindow(); // Close window and OpenGL context
    return 0;
}
