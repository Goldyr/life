#include "raylib.h"
#include <stddef.h>
// #include <stdio.h>
#include <string.h>

#define WIDTH 640
#define HEIGHT 360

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

int trippyNeighbours(bool (*cells)[HEIGHT], int i, int j) {
    int neighbours_alive = 0;

    // 4 6
    if (cells[i - 1][j] == true) {
        neighbours_alive++;
    }
    if (cells[i + 1][j] == true) {
        neighbours_alive++;
    }
    // 2 8
    if (cells[i][j + 1] == true) {
        neighbours_alive++;
    }
    if (cells[i][j - 1] == true) {
        neighbours_alive++;
    }
    // 1 3
    if (cells[i - 1][j - 1] == true) {
        neighbours_alive++;
    }
    if (cells[i + 1][j - 1] == true) {
        neighbours_alive++;
    }
    // 7 9
    if (cells[i - 1][j + 1] == true) {
        neighbours_alive++;
    }
    if (cells[i + 1][j + 1] == true) {
        neighbours_alive++;
    }
    return neighbours_alive;
}
// TODO: fix this not checking neighbours correctly also i, j names for
// arguments suck
int neighboursAlive(bool (*cells)[HEIGHT], int i, int j) {
    int neighbours_alive = 0;

    for (int x = i; x < (i + 3); x++) {
        if (cells[x][j] == true) {
            neighbours_alive++;
        }
    }
    for (int y = j; y < (j + 3); y++) {
        if (cells[i][y] == true) {
            neighbours_alive++;
        }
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

    //    for(int i = 0; i < 50; i++){
    // for(int j = 0; j < 50; j++){
    //     cells[WIDTH/2+i][HEIGHT/2+j] = true;
    // }
    //    }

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

        for (int i = 0; i < WIDTH; i++) {
            for (int j = 0; j < HEIGHT; j++) {
                int neighbours_alive = neighboursAlive(cells, i, j);
                // int neighbours_alive = trippyNeighbours(cells, i, j);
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
