#include "raylib.h"
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define u32 uint32_t
#define u16 uint16_t
#define u8 uint8_t

// #define WIDTH 320
// #define HEIGHT 180

// #define WIDTH 640
// #define HEIGHT 360

#define WIDTH 1920
#define HEIGHT 1080

// 0 = unlimited
#define FRAMERATE 0

// DA
typedef struct Point {
    u16 x;
    u16 y;
} Point;

typedef struct DynamicArray {
    Point *points;
    u32 count;
    u32 cap;
} DynamicArray;

DynamicArray *da_init(u32 cap) {
    DynamicArray *da = (DynamicArray *)malloc(sizeof(DynamicArray));
    da->points = (Point *)malloc(sizeof(Point) * cap);
    da->count = 0;
    da->cap = cap;
    return da;
}

void da_add_point(DynamicArray *da, u16 x, u16 y) {
    if (da->count == da->cap) {
        da->cap = da->cap * 2;
        da->points = realloc(da->points, sizeof(Point) * da->cap);
    }
    da->points[da->count] = (Point){.x = x, .y = y};
    da->count++;
}

void da_free(DynamicArray *da) {
    free(da->points);
    free(da);
}

void da_clear(DynamicArray *da) { da->count = 0; }

// NOTE: works only on same capacity arrays
void da_swap(DynamicArray *a, DynamicArray *b) {
    // funca
    if (a->cap == b->cap) {
        Point *temp = a->points;
        a->points = b->points;
        u32 temp_c = a->count;
        a->count = b->count;
        b->points = temp;
        b->count = temp_c;
    }
}
// DA END

// row centric
int offset(u32 x, u32 y) { return (y * WIDTH + x); }

int neighboursAlive(u8 *cells, u32 generation, u32 *visited,
                    DynamicArray *da_candidates, u16 i, u16 j) {

    int neighbours_alive = 0;
    for (int x = -1; x <= 1; ++x) {
        for (int y = -1; y <= 1; ++y) {
            int temp_x = (int)i + x;
            int temp_y = (int)j + y;
            // ignore center
            if (x == 0 && y == 0) {
                continue;
            }
            // dont go over borders
            if (temp_x >= 0 && temp_x < WIDTH && temp_y >= 0 &&
                temp_y < HEIGHT) {
                if (cells[offset(temp_x, temp_y)] == true) {
                    neighbours_alive++;
                } else if (da_candidates != NULL) {
                    if (visited[offset(temp_x, temp_y)] != generation) {
                        da_add_point(da_candidates, temp_x, temp_y);
                        visited[offset(temp_x, temp_y)] = generation;
                    }
                }
            }
        }
    }

    return neighbours_alive;
}

void rand_pattern(DynamicArray *da, u32 seed) {
    if (seed != 0) {
        srand(seed);
    }
    for (int i = 0; i < 500000; i++) {
        da_add_point(da, rand() % WIDTH, rand() % HEIGHT);
    }
}

int main(void) {
    InitWindow(WIDTH, HEIGHT, "Game of life");
    Image image = GenImageColor(WIDTH, HEIGHT, BLACK);
    Texture2D texture = LoadTextureFromImage(image);
    Color *pixels = (Color *)image.data;

    DynamicArray *da_alive = da_init(WIDTH * HEIGHT);
    DynamicArray *da_alive_next = da_init(WIDTH * HEIGHT);
    DynamicArray *da_candidates = da_init(WIDTH * HEIGHT);

    u8 *cells = (u8 *)calloc(WIDTH * HEIGHT, sizeof(u8));
    // holds the last generation a position was visited
    u32 *visited = (u32 *)calloc(WIDTH * HEIGHT, sizeof(u32));

    u32 info_generation = 0;
    const u32 info_stop = 300;
    u16 info_fps_count[info_stop];
    u32 info_cells_count[info_stop];

    rand_pattern(da_alive, 0);

    SetTargetFPS(FRAMERATE);

    while (!WindowShouldClose() &&
           info_generation !=
               info_stop) // Detect window close button or ESC key
    {
        u32 info_cells_alive = 0;
        BeginDrawing();
        // pixels its also in charge of black spots
        ClearBackground(BLACK);

        // DRAW
        for (u32 index = 0; index < da_alive->count; index++) {
            Point curr = da_alive->points[index];
            info_cells_alive++;
            cells[offset(curr.x, curr.y)] = true;
            // DrawPixel(curr.x, curr.y, GREEN);
            pixels[offset(curr.x, curr.y)] = GREEN;
        }
        UpdateTexture(texture, pixels);
        DrawTexture(texture, 0, 0, WHITE);

        // CHECK ALIVE
        for (u32 index = 0; index < da_alive->count; ++index) {
            Point curr = da_alive->points[index];
            int neighbours_alive = neighboursAlive(
                cells, info_generation, visited, da_candidates, curr.x, curr.y);
            if (neighbours_alive == 2 || neighbours_alive == 3) {
                da_add_point(da_alive_next, curr.x, curr.y);
            }
        }

        // CHECK CANDIDATES
        for (u32 index = 0; index < da_candidates->count; ++index) {
            Point curr = da_candidates->points[index];
            int neighbours_alive = neighboursAlive(
                cells, info_generation, visited, NULL, curr.x, curr.y);
            if (neighbours_alive == 3) {
                da_add_point(da_alive_next, curr.x, curr.y);
            }
        }

        // NOTE: Could be called instead
        // memset(cells, 0, WIDTH * HEIGHT * sizeof(u8));
        // memset(pixels, 0, WIDTH * HEIGHT * sizeof(Color));
        for (u32 index = 0; index < da_alive->count; ++index) {
            Point curr = da_alive->points[index];
            cells[offset(curr.x, curr.y)] = false;
            pixels[offset(curr.x, curr.y)] = BLACK;
        }
        da_swap(da_alive_next, da_alive);
        da_clear(da_alive_next);
        da_clear(da_candidates);

        // INFO
        info_fps_count[info_generation] = GetFPS();
        info_cells_count[info_generation] = info_cells_alive;
        info_generation++;

        EndDrawing();
    }
    // Cleanup
    free(cells);
    da_free(da_alive);
    da_free(da_alive_next);
    da_free(da_candidates);
    UnloadImage(image);
    UnloadTexture(texture);
    CloseWindow();

    // Info
    u32 i, ac1, ac2, average_fps, average_cells_alive;
    ac1 = 0;
    ac2 = 0;
    for (i = 0; i < info_generation; ++i) {
        ac1 += info_fps_count[i];
        ac2 += info_cells_count[i];
    }
    average_fps = ac1 / info_generation;
    average_cells_alive = ac2 / info_generation;
    printf("GENERATIONS PLAYED%u\n", info_generation);
    printf("average fps %u\n", average_fps);
    printf("average cells alive %u\n", average_cells_alive);
    return 0;
}
