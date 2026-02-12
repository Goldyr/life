#include "raylib.h"
// #include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 640
#define HEIGHT 360

#define STACK_INIT_CAP 256

// #define WIDTH 1920
// #define HEIGHT 1080

#define FRAMERATE 60

void checkNeighbourNeighbours(bool (*cells)[HEIGHT],
                              bool (*future_cells)[HEIGHT], int i, int j);
int neighboursAlive(bool (*cells)[HEIGHT], bool (*future_cells)[HEIGHT], int i,
                    int j, bool deep_search);
void copyMatrix(void *src, void *dest);
void colorCells(bool (*cells)[HEIGHT]);

// typedef struct SimpleCoord {
//     int x;
//     int y;
// } coord_t;
//
// // STACK
// typedef struct Stack {
//     int cap;
//     coord_t values[STACK_INIT_CAP];
//     int top;
// } stack_t;
//
// void my_push(stack_t *stack, int x, int y);
// coord_t my_pop(stack_t *stack);
//
// void my_push(stack_t *stack, int x, int y) {
//     coord_t new_value = {.x = x, .y = y};
//     if (stack->top < stack->cap) {
//         stack->values[stack->top] = new_value;
//         stack->top++;
//     } else {
//         coord_t temp_values[stack->cap * 2];
//         memcpy(temp_values, stack->values, sizeof(coord_t) * stack->cap);
//         stack->cap = stack->cap * 2;
//     }
// }
//
// coord_t my_pop(stack_t *stack) {
//     if (stack->top > 0) {
//         coord_t value = stack->values[stack->top];
//         stack->top = stack->top - 1;
//         return value;
//     }
//     // WARNING: no te mandes cagadas
//     exit(69);
// }
// STACK

void copyMatrix(void *src, void *dest) {
    memcpy(src, dest, (sizeof(bool) * WIDTH * HEIGHT));
}

void colorCells(bool (*cells)[HEIGHT]) {
    ClearBackground(BLACK);
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            if (cells[i][j] == true) {
                DrawPixel(i, j, GREEN);
            }
        }
    }
}

int neighboursAlive(bool (*cells)[HEIGHT], bool (*future_cells)[HEIGHT], int i,
                    int j, bool deep_search) {
    // 7 8 9
    // 4 x 7
    // 1 2 3
    int neighbours_alive = 0;

    // 4 6
    if ((cells[i - 1][j] == true) && (i > 0)) {
        neighbours_alive++;
    } else if (deep_search == true) {
        checkNeighbourNeighbours(cells, future_cells, i - 1, j);
    }
    if ((cells[i + 1][j] == true) && (i < WIDTH)) {
        neighbours_alive++;
    } else if (deep_search == true) {
        checkNeighbourNeighbours(cells, future_cells, i + 1, j);
    }

    // 2 8
    if ((cells[i][j + 1] == true) && (j < HEIGHT)) {
        neighbours_alive++;
    } else if (deep_search == true) {
        checkNeighbourNeighbours(cells, future_cells, i, j + 1);
    }

    if ((cells[i][j - 1] == true) && (j > 0)) {
        neighbours_alive++;
    } else if (deep_search == true) {
        checkNeighbourNeighbours(cells, future_cells, i, j - 1);
    }

    // 1 3
    if ((cells[i - 1][j - 1] == true) && (i > 0) && (j > 0)) {
        neighbours_alive++;
    } else if (deep_search == true) {
        checkNeighbourNeighbours(cells, future_cells, i - 1, j - 1);
    }

    if (cells[i + 1][j - 1] == true && (i < WIDTH) && (j > 0)) {
        neighbours_alive++;
    } else if (deep_search == true) {
        checkNeighbourNeighbours(cells, future_cells, i + 1, j - 1);
    }

    // 7 9
    if ((cells[i - 1][j + 1] == true) && (i > 0) && (j < HEIGHT)) {
        neighbours_alive++;
    } else if (deep_search == true) {
        checkNeighbourNeighbours(cells, future_cells, i - 1, j + 1);
    }

    if ((cells[i + 1][j + 1] == true) && (i < WIDTH) && (j < HEIGHT)) {
        neighbours_alive++;
    } else if (deep_search == true) {
        checkNeighbourNeighbours(cells, future_cells, i + 1, j + 1);
    }

    return neighbours_alive;
}

void checkNeighbourNeighbours(bool (*cells)[HEIGHT],
                              bool (*future_cells)[HEIGHT], int i, int j) {
    int neighbours_neighbours_alive =
        neighboursAlive(cells, future_cells, i, j, false);
    if (neighbours_neighbours_alive == 3 || neighbours_neighbours_alive == 2) {
        // Born
        future_cells[i][j] = true;
    }
}

int main(void) {
    // Initialization
    InitWindow(WIDTH, HEIGHT, "Game of life");

    bool cells[WIDTH][HEIGHT] = {false};
    bool future_cells[WIDTH][HEIGHT] = {false};

    int mid_x = WIDTH / 2;
    int mid_y = HEIGHT / 2;

    future_cells[mid_x][mid_y] = true;
    future_cells[mid_x][mid_y - 2] = true;
    future_cells[mid_x - 1][mid_y - 2] = true;
    future_cells[mid_x - 1][mid_y - 1] = true;
    future_cells[mid_x - 1][mid_y] = true;

    // future_cells[mid_x][mid_y] = true;
    // future_cells[mid_x + 1][mid_y] = true;
    // future_cells[mid_x + 1][mid_y + 1] = true;
    // future_cells[mid_x + 1][mid_y + 2] = true;
    // future_cells[mid_x + 2][mid_y + 2] = true;
    // future_cells[mid_x + 2][mid_y + 3] = true;
    // future_cells[mid_x + 3][mid_y + 3] = true;

    // pulse
    // future_cells[253][253] = true;
    // future_cells[254][253] = true;
    // future_cells[255][253] = true;

    SetTargetFPS(FRAMERATE);

    while (!WindowShouldClose()) // Detect window close button or ESC key
    {
        copyMatrix(cells, future_cells);
        BeginDrawing();
        colorCells(cells);

        // NOTE: RULES
        //- If a LIFE cell has fewer than two immediate neighbors, it dies of
        // loneliness.
        //- If a LIFE cell has more than three immediate neighbors, it dies of
        // overcrowding.
        //- If an empty square has exactly three LIFE cells as immediate
        // neighbors, a new cell is born in the square.
        //- Births and deaths all take place exactly at the change of
        // generations. Thus a dying cell may help birth a new one, but a
        // newborn cell may not resurrect a dying cell, nor may one dying cell
        // stave off death for another by lowering the local population density.

        // WARN: this version kills them in main newer version kills them on a
        // second call in neighboursAlive() for (int i = 0; i < WIDTH; i++) {
        //     for (int j = 0; j < HEIGHT; j++) {
        //         int neighbours_alive = neighboursAlive(cells, i, j);
        //         if (cells[i][j] == true) {
        //             if (neighbours_alive < 2) {
        //                 // Loneliness
        //                 future_cells[i][j] = false;
        //             } else if (neighbours_alive > 3) {
        //                 // Overcrowd
        //                 future_cells[i][j] = false;
        //             }
        //         } else if (cells[i][j] == false) {
        //             if (neighbours_alive == 3 || neighbours_alive == 2) {
        //                 // Nacio
        //                 future_cells[i][j] = true;
        //             }
        //         }
        //     }
        // }

        for (int i = 0; i < WIDTH; i++) {
            for (int j = 0; j < HEIGHT; j++) {
                if (cells[i][j] == true) {
                    int neighbours_alive =
                        neighboursAlive(cells, future_cells, i, j, true);
                    if (neighbours_alive < 2) {
                        // Loneliness
                        future_cells[i][j] = false;
                    } else if (neighbours_alive > 3) {
                        // Overcrowd
                        future_cells[i][j] = false;
                    }
                }
            }
        }
        EndDrawing();
    }

    // De-Initialization
    CloseWindow(); // Close window and OpenGL context
    return 0;
}
