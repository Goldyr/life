#include "raylib.h"
#include <stddef.h>
// #include <stdio.h>
#include <string.h>

#define WIDTH 640
#define HEIGHT 360
// #define WIDTH 1920
// #define HEIGHT 1080

#define FRAMERATE 60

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

// TODO: do something on 0 - 1 and on MAX + 1 cases
int neighboursAlive(bool (*cells)[HEIGHT], int i, int j) {
    // 7 8 9
    // 4 x 7
    // 1 2 3
    int neighbours_alive = 0;

    // 4 6
    if ((cells[i - 1][j] == true) && (i > 0)) {
        neighbours_alive++;
    }
    if ((cells[i + 1][j] == true) && (i < WIDTH)) {
        neighbours_alive++;
    }
    // 2 8
    if ((cells[i][j + 1] == true) && (j < HEIGHT)) {
        neighbours_alive++;
    }
    if ((cells[i][j - 1] == true) && (j > 0)) {
        neighbours_alive++;
    }
    // 1 3
    if ((cells[i - 1][j - 1] == true) && (i > 0) && (j > 0)) {
        neighbours_alive++;
    }
    if (cells[i + 1][j - 1] == true && (i < WIDTH) && (j > 0)) {
        neighbours_alive++;
    }
    // 7 9
    if ((cells[i - 1][j + 1] == true) && (i > 0) && (j < HEIGHT)) {
        neighbours_alive++;
    }
    if ((cells[i + 1][j + 1] == true) && (i < WIDTH) && (j < HEIGHT)) {
        neighbours_alive++;
    }
    return neighbours_alive;
}

int main(void) {
    // Initialization
    InitWindow(WIDTH, HEIGHT, "Game of life");

    bool cells[WIDTH][HEIGHT] = {false};
    bool future_cells[WIDTH][HEIGHT] = {false};

    int mid_x = WIDTH / 2;
    int mid_y = HEIGHT / 2;

    // future_cells[mid_x][mid_y] = true;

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

        for (int i = 0; i < WIDTH; i++) {
            for (int j = 0; j < HEIGHT; j++) {
                int neighbours_alive = neighboursAlive(cells, i, j);
                if (cells[i][j] == true) {
                    if (neighbours_alive < 2) {
                        // Loneliness
                        future_cells[i][j] = false;
                        // printf("LOG: %d %d is dying of loneliness \n", i, j);
                    } else if (neighbours_alive > 3) {
                        // Overcrowd
                        future_cells[i][j] = false;
                        // printf("LOG: %d %d is dying of overcrowding \n", i,
                        // j);
                    }
                } else if (cells[i][j] == false) {
                    if (neighbours_alive == 3 || neighbours_alive == 2) {
                        // Nacio
                        // printf("LOG: %d %d is being born \n", i, j);
                        future_cells[i][j] = true;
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
