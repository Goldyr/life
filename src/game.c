#include "raylib.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 640
#define HEIGHT 360

// #define WIDTH 1920
// #define HEIGHT 1080

#define FRAMERATE 60

// row centric
int offset(int x, int y) { return (y * WIDTH + x); }

int neighboursAlive(bool *cells, int i, int j);

int neighboursAlive(bool *cells, int i, int j) {
    int neighbours_alive = 0;
    for (int x = -1; x <= 1; ++x) {
        for (int y = -1; y <= 1; ++y) {
            int temp_x = i + x;
            int temp_y = j + y;
            // ignore center
            if (x == 0 && y == 0) {
                continue;
            }
            // dont go over borders
            if (temp_x >= 0 && temp_x < WIDTH && temp_y >= 0 &&
                temp_y < HEIGHT) {
                if (cells[offset(temp_x, temp_y)] == true) {
                    neighbours_alive++;
                }
            }
        }
    }

    return neighbours_alive;
}

int main(void) {
    // Initialization
    InitWindow(WIDTH, HEIGHT, "Game of life");
    Image image = GenImageColor(WIDTH, HEIGHT, BLACK);
    Texture2D texture = LoadTextureFromImage(image);
    Color *pixels = (Color *)image.data;

    bool *cells = (bool *)calloc(WIDTH * HEIGHT, sizeof(bool));
    bool *future_cells = (bool *)calloc(WIDTH * HEIGHT, sizeof(bool));

    int mid_x = WIDTH / 2;
    int mid_y = HEIGHT / 2;

    // slider
    // future_cells[offset(mid_x, mid_y)] = true;
    // future_cells[offset(mid_x + 1, mid_y - 1)] = true;
    // future_cells[offset(mid_x + 2, mid_y - 1)] = true;
    // future_cells[offset(mid_x + 2, mid_y)] = true;
    // future_cells[offset(mid_x + 2, mid_y + 1)] = true;

    // future_cells[offset(mid_x, mid_y)] = true;
    // future_cells[offset(mid_x + 1, mid_y)] = true;
    // future_cells[offset(mid_x + 1, mid_y - 2)] = true;
    // future_cells[offset(mid_x + 3, mid_y - 1)] = true;
    // future_cells[offset(mid_x + 4, mid_y)] = true;
    // future_cells[offset(mid_x + 5, mid_y)] = true;
    // future_cells[offset(mid_x + 6, mid_y)] = true;

    SetTargetFPS(FRAMERATE);

    while (!WindowShouldClose()) // Detect window close button or ESC key
    {
        for (int i = 0; i < WIDTH; i++) {
            for (int j = 0; j < HEIGHT; j++) {
                if (cells[offset(i, j)] == true) {
                    // DrawPixel(i, j, GREEN);
                    pixels[offset(i, j)] = BLACK;
                }
            }
        }
        bool *temp = cells;
        cells = future_cells;
        future_cells = temp;
        memset(future_cells, 0, WIDTH * HEIGHT * sizeof(bool));

        BeginDrawing();

        ClearBackground(BLACK);
        for (int i = 0; i < WIDTH; i++) {
            for (int j = 0; j < HEIGHT; j++) {
                if (cells[offset(i, j)] == true) {
                    // DrawPixel(i, j, GREEN);
                    pixels[offset(i, j)] = GREEN;
                }
            }
        }

        UpdateTexture(texture, pixels);
        DrawTexture(texture, 0, 0, WHITE);
        DrawFPS(0, 0);

        for (int i = 0; i < WIDTH; i++) {
            for (int j = 0; j < HEIGHT; j++) {
                int neighbours_alive = neighboursAlive(cells, i, j);
                if (cells[offset(i, j)] == true) {
                    //                     1 <- cool views
                    if (neighbours_alive < 2 || neighbours_alive > 3) {
                        // Loneliness
                        future_cells[offset(i, j)] = false;
                    } else {
                        // Survives, neighbours == 3
                        future_cells[offset(i, j)] = true;
                    }
                } else if (neighbours_alive == 3) {
                    future_cells[offset(i, j)] = true;
                }
            }
        }

        EndDrawing();
    }

    free(cells);
    free(future_cells);
    UnloadImage(image);
    UnloadTexture(texture);
    CloseWindow(); // Close window and OpenGL context
    return 0;
}
