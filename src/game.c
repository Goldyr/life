#include "ll.h"
#include "raylib.h"
#include <stdbool.h>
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
#define FRAMERATE 60

// DA
typedef struct Point {
    u16 x;
    u16 y;
    u32 *last_gen_visited;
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

void da_swap_points(DynamicArray *da_from, DynamicArray *da_to) {
    // funca
    if (da_from->cap == da_to->cap) {
        Point *temp = da_from->points;
        da_from->points = da_to->points;
        da_to->points = temp;
    }
}
// DA END

// row centric
int offset(u32 x, u32 y) { return (y * WIDTH + x); }

// PATTERNS

void infinite_growth(DynamicArray *da, int x, int y) {
    da_add_point(da, x, y);
    da_add_point(da, x + 1, y);
    da_add_point(da, x + 2, y);
    da_add_point(da, x + 4, y);
    da_add_point(da, x, y + 1);
    da_add_point(da, x + 3, y + 2);
    da_add_point(da, x + 4, y + 2);
    da_add_point(da, x + 1, y + 3);
    da_add_point(da, x + 2, y + 3);
    da_add_point(da, x + 4, y + 3);
    da_add_point(da, x, y + 4);
    da_add_point(da, x + 2, y + 4);
    da_add_point(da, x + 4, y + 4);
}

void gosper_glider_gun(DynamicArray *da, int x, int y) {
    // Left square
    da_add_point(da, x, y);
    da_add_point(da, x + 1, y);
    da_add_point(da, x, y + 1);
    da_add_point(da, x + 1, y + 1);
    da_add_point(da, x + 10, y);
    da_add_point(da, x + 10, y + 1);
    da_add_point(da, x + 10, y + 2);
    da_add_point(da, x + 11, y - 1);
    da_add_point(da, x + 11, y + 3);
    da_add_point(da, x + 12, y - 2);
    da_add_point(da, x + 12, y + 4);
    da_add_point(da, x + 13, y - 2);
    da_add_point(da, x + 13, y + 4);
    da_add_point(da, x + 14, y + 1);
    da_add_point(da, x + 15, y - 1);
    da_add_point(da, x + 15, y + 3);
    da_add_point(da, x + 16, y);
    da_add_point(da, x + 16, y + 1);
    da_add_point(da, x + 16, y + 2);
    da_add_point(da, x + 17, y + 1);
    da_add_point(da, x + 20, y - 2);
    da_add_point(da, x + 20, y - 1);
    da_add_point(da, x + 20, y);
    da_add_point(da, x + 21, y - 2);
    da_add_point(da, x + 21, y - 1);
    da_add_point(da, x + 21, y);
    da_add_point(da, x + 22, y - 3);
    da_add_point(da, x + 22, y + 1);
    da_add_point(da, x + 24, y - 4);
    da_add_point(da, x + 24, y - 3);
    da_add_point(da, x + 24, y + 1);
    da_add_point(da, x + 24, y + 2);
    da_add_point(da, x + 34, y - 2);
    da_add_point(da, x + 34, y - 1);
    da_add_point(da, x + 35, y - 2);
    da_add_point(da, x + 35, y - 1);
}

void slider(LinkedList *ll_alive, u16 mid_x, u16 mid_y) {
    ll_add_node(ll_alive, mid_x, mid_y);
    ll_add_node(ll_alive, mid_x + 1, mid_y - 1);
    ll_add_node(ll_alive, mid_x + 2, mid_y - 1);
    ll_add_node(ll_alive, mid_x + 2, mid_y);
    ll_add_node(ll_alive, mid_x + 2, mid_y + 1);
}

// END PATTERNS

int neighboursAlive(u8 *cells, u32 generation, u32 *visited,
                    DynamicArray *da_candidates, u16 i, u16 j) {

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
            // TODO:: CHANGE TO USING THE GENERATION TO CHECK IF IT WAS VISITED
            // THIS GENERATION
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

void chaos(DynamicArray *da, int x, int y) {
    for (int i = 0; i < 200; i++) {
        for (int j = 0; j < 200; j++) {
            if ((i + x < WIDTH && i + x > 0) && (j + j < HEIGHT && j + y > 0)) {

                if ((i + j) % 2 == 0 && (i * j) % 7 < 3) {
                    da_add_point(da, x + i, y + j);
                }
                if ((i ^ j) % 13 < 5) {
                    da_add_point(da, x + i, y + j);
                }
                if (rand() % 100 < 15) {
                    da_add_point(da, x + i, y + j);
                }
            }
        }
    }
}

void rand_pattern(DynamicArray *da, u32 x, u32 y, u32 lucky) {
    srand(lucky);
    for (int i = 0; i < 250000; i++) {
        da_add_point(da, rand() % WIDTH, rand() % HEIGHT);
    }
}

int main(int argc, char *argv[]) {
    // Initialization
    InitWindow(WIDTH, HEIGHT, "Game of life");
    Image image = GenImageColor(WIDTH, HEIGHT, BLACK);
    Texture2D texture = LoadTextureFromImage(image);
    Color *pixels = (Color *)image.data;

    DynamicArray *da_alive = da_init(WIDTH * HEIGHT);
    DynamicArray *da_alive_next = da_init(WIDTH * HEIGHT);
    DynamicArray *da_candidates = da_init(WIDTH * HEIGHT);

    u8 *cells = (u8 *)calloc(WIDTH * HEIGHT, sizeof(u8));
    // used to have bool now holds the last generation it was visited
    u32 *visited = (u32 *)calloc(WIDTH * HEIGHT, sizeof(u32));
    u32 generation = 0;

    int mid_x = WIDTH / 2;
    int mid_y = HEIGHT / 2;

    rand_pattern(da_alive, mid_x, mid_y, 0);

    SetTargetFPS(FRAMERATE);

    while (!WindowShouldClose()) // Detect window close button or ESC key
    {
        int number_of_cell = 0;
        memset(pixels, 0, WIDTH * HEIGHT * sizeof(Color));
        BeginDrawing();
        ClearBackground(BLACK);

        for (u32 index = 0; index < da_alive->count; ++index) {
            Point curr = da_alive->points[index];
            number_of_cell++;
            cells[offset(curr.x, curr.y)] = true;
            pixels[offset(curr.x, curr.y)] = GREEN;
        }

        // if (number_of_cell % 10000 == 0) {
        // printf("CELLS ALIVE: %d\n", number_of_cell);
        // }

        UpdateTexture(texture, pixels);
        DrawTexture(texture, 0, 0, WHITE);
        DrawFPS(0, 0);

        // ALIVE
        for (u32 index = 0; index < da_alive->count; ++index) {
            Point curr = da_alive->points[index];
            int neighbours_alive = neighboursAlive(
                cells, generation, visited, da_candidates, curr.x, curr.y);
            if (neighbours_alive < 2 || neighbours_alive > 3) {
                // Loneliness
            } else {
                // Survives, neighbours == 3
                da_add_point(da_alive_next, da_alive->points[index].x,
                             da_alive->points[index].y);
            }
        }

        // CANDIDATES
        for (u32 index = 0; index < da_candidates->count; ++index) {
            Point curr = da_candidates->points[index];
            int neighbours_alive = neighboursAlive(cells, generation, visited,
                                                   NULL, curr.x, curr.y);
            if (neighbours_alive == 3) {
                da_add_point(da_alive_next, curr.x, curr.y);
            }
        }

        da_swap_points(da_alive_next, da_alive);
        da_clear(da_alive_next);
        da_clear(da_candidates);
        memset(cells, 0, WIDTH * HEIGHT * sizeof(u8));
        // memset(visited, 0, WIDTH * HEIGHT * sizeof(u8));
        generation++;

        EndDrawing();
    }

    free(cells);
    // free(visited);
    da_free(da_alive);
    da_free(da_alive_next);
    da_free(da_candidates);
    UnloadImage(image);
    UnloadTexture(texture);
    CloseWindow(); // Close window and OpenGL context
    return 0;
}
