#include "ll.h"
#include "raylib.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define u32 u_int32_t

#define WIDTH 640
#define HEIGHT 360

// #define WIDTH 1920
// #define HEIGHT 1080

// 0 = unlimited
#define FRAMERATE 60

// DA
typedef struct Point {
    u16 x;
    u16 y;
} Point;

// row centric
int offset(int x, int y) { return (y * WIDTH + x); }

// PATTERNS
void example(LinkedList *ll, int x, int y) {
    ll_add_node(ll, x, y);
    ll_add_node(ll, x + 1, y);
    ll_add_node(ll, x + 1, y - 2);
    ll_add_node(ll, x + 3, y - 1);
    ll_add_node(ll, x + 4, y);
    ll_add_node(ll, x + 5, y);
    ll_add_node(ll, x + 6, y);
    // Row 1
    ll_add_node(ll, x + 22, y + 1);
    ll_add_node(ll, x + 24, y + 1);
    // Row 2
    ll_add_node(ll, x + 12, y + 2);
    ll_add_node(ll, x + 13, y + 2);
    ll_add_node(ll, x + 20, y + 2);
    ll_add_node(ll, x + 21, y + 2);
    ll_add_node(ll, x + 34, y + 2);
    ll_add_node(ll, x + 35, y + 2);
    // Row 3
    ll_add_node(ll, x + 11, y + 3);
    ll_add_node(ll, x + 15, y + 3);
    ll_add_node(ll, x + 20, y + 3);
    ll_add_node(ll, x + 21, y + 3);
    ll_add_node(ll, x + 34, y + 3);
    ll_add_node(ll, x + 35, y + 3);
    // Row 4
    ll_add_node(ll, x, y + 4);
    ll_add_node(ll, x + 1, y + 4);
    ll_add_node(ll, x + 10, y + 4);
    ll_add_node(ll, x + 16, y + 4);
    ll_add_node(ll, x + 20, y + 4);
    ll_add_node(ll, x + 21, y + 4);
    // Row 5
    ll_add_node(ll, x, y + 5);
    ll_add_node(ll, x + 1, y + 5);
    ll_add_node(ll, x + 10, y + 5);
    ll_add_node(ll, x + 14, y + 5);
    ll_add_node(ll, x + 16, y + 5);
    ll_add_node(ll, x + 17, y + 5);
    ll_add_node(ll, x + 22, y + 5);
    ll_add_node(ll, x + 24, y + 5);
    // Row 6
    ll_add_node(ll, x + 10, y + 6);
    ll_add_node(ll, x + 16, y + 6);
    ll_add_node(ll, x + 24, y + 6);
    // Row 7
    ll_add_node(ll, x + 11, y + 7);
    ll_add_node(ll, x + 15, y + 7);
    // Row 8
    ll_add_node(ll, x + 12, y + 8);
    ll_add_node(ll, x + 13, y + 8);
}

void slider(LinkedList *ll_alive, u16 mid_x, u16 mid_y) {
    ll_add_node(ll_alive, mid_x, mid_y);
    ll_add_node(ll_alive, mid_x + 1, mid_y - 1);
    ll_add_node(ll_alive, mid_x + 2, mid_y - 1);
    ll_add_node(ll_alive, mid_x + 2, mid_y);
    ll_add_node(ll_alive, mid_x + 2, mid_y + 1);
}

void infinite_growth(LinkedList *ll, int x, int y) {
    ll_add_node(ll, x, y);
    ll_add_node(ll, x + 1, y);
    ll_add_node(ll, x + 2, y);
    ll_add_node(ll, x + 4, y);
    ll_add_node(ll, x, y + 1);
    ll_add_node(ll, x + 3, y + 2);
    ll_add_node(ll, x + 4, y + 2);
    ll_add_node(ll, x + 1, y + 3);
    ll_add_node(ll, x + 2, y + 3);
    ll_add_node(ll, x + 4, y + 3);
    ll_add_node(ll, x, y + 4);
    ll_add_node(ll, x + 2, y + 4);
    ll_add_node(ll, x + 4, y + 4);
}

void gosper_glider_gun(LinkedList *ll, int x, int y) {
    // Left square
    ll_add_node(ll, x, y);
    ll_add_node(ll, x + 1, y);
    ll_add_node(ll, x, y + 1);
    ll_add_node(ll, x + 1, y + 1);
    // Left fish
    ll_add_node(ll, x + 10, y);
    ll_add_node(ll, x + 10, y + 1);
    ll_add_node(ll, x + 10, y + 2);
    ll_add_node(ll, x + 11, y - 1);
    ll_add_node(ll, x + 11, y + 3);
    ll_add_node(ll, x + 12, y - 2);
    ll_add_node(ll, x + 12, y + 4);
    ll_add_node(ll, x + 13, y - 2);
    ll_add_node(ll, x + 13, y + 4);
    ll_add_node(ll, x + 14, y + 1);
    ll_add_node(ll, x + 15, y - 1);
    ll_add_node(ll, x + 15, y + 3);
    ll_add_node(ll, x + 16, y);
    ll_add_node(ll, x + 16, y + 1);
    ll_add_node(ll, x + 16, y + 2);
    ll_add_node(ll, x + 17, y + 1);
    // Right fish
    ll_add_node(ll, x + 20, y - 2);
    ll_add_node(ll, x + 20, y - 1);
    ll_add_node(ll, x + 20, y);
    ll_add_node(ll, x + 21, y - 2);
    ll_add_node(ll, x + 21, y - 1);
    ll_add_node(ll, x + 21, y);
    ll_add_node(ll, x + 22, y - 3);
    ll_add_node(ll, x + 22, y + 1);
    ll_add_node(ll, x + 24, y - 4);
    ll_add_node(ll, x + 24, y - 3);
    ll_add_node(ll, x + 24, y + 1);
    ll_add_node(ll, x + 24, y + 2);
    // Right square
    ll_add_node(ll, x + 34, y - 2);
    ll_add_node(ll, x + 34, y - 1);
    ll_add_node(ll, x + 35, y - 2);
    ll_add_node(ll, x + 35, y - 1);
}
// END PATTERNS

int neighboursAlive(bool *cells, bool *visited, LinkedList *ll_candidates,
                    u16 i, u16 j) {
    // LL = NULL = NO CANDIDATES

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
                } else if (ll_candidates != NULL) {
                    if (visited[offset(temp_x, temp_y)] == false) {
                        ll_add_node(ll_candidates, temp_x, temp_y);
                        visited[offset(temp_x, temp_y)] = true;
                    }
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

    LinkedList *ll_alive = ll_init();
    LinkedList *ll_alive_next = ll_init();
    LinkedList *ll_candidates = ll_init();

    bool *cells = (bool *)calloc(WIDTH * HEIGHT, sizeof(bool));
    bool *visited = (bool *)calloc(WIDTH * HEIGHT, sizeof(bool));

    int mid_x = WIDTH / 2;
    int mid_y = HEIGHT / 2;
    // example(ll_alive, mid_x, mid_y);
    infinite_growth(ll_alive, mid_x, mid_y);
    // gosper_glider_gun(ll_alive, mid_x, mid_y);

    // ll_add_node(ll_alive, mid_x, mid_y);
    // ll_add_node(ll_alive, mid_x + 1, mid_y);
    // ll_add_node(ll_alive, mid_x + 1, mid_y);
    // ll_add_node(ll_alive, mid_x + 3, mid_y);
    // ll_add_node(ll_alive, mid_x + 4, mid_y);
    // ll_add_node(ll_alive, mid_x + 5, mid_y);
    // ll_add_node(ll_alive, mid_x + 6, mid_y);

    SetTargetFPS(FRAMERATE);

    while (!WindowShouldClose()) // Detect window close button or ESC key
    {
        memset(pixels, 0, WIDTH * HEIGHT * sizeof(Color));

        BeginDrawing();

        ClearBackground(BLACK);
        for (Node *curr = ll_alive->head; curr != NULL; curr = curr->next) {
            cells[offset(curr->x, curr->y)] = true;
            pixels[offset(curr->x, curr->y)] = GREEN;
        }

        UpdateTexture(texture, pixels);
        DrawTexture(texture, 0, 0, WHITE);
        DrawFPS(0, 0);

        // ALIVE
        for (Node *curr = ll_alive->head; curr != NULL; curr = curr->next) {
            int neighbours_alive = neighboursAlive(
                cells, visited, ll_candidates, curr->x, curr->y);
            if (neighbours_alive < 2 || neighbours_alive > 3) {
                // Loneliness
            } else {
                // Survives, neighbours == 3
                ll_add_node(ll_alive_next, curr->x, curr->y);
            }
        }
        // CANDIDATES
        for (Node *curr = ll_candidates->head; curr != NULL;
             curr = curr->next) {
            int neighbours_alive =
                neighboursAlive(cells, visited, NULL, curr->x, curr->y);
            if (neighbours_alive == 3) {
                ll_add_node(ll_alive_next, curr->x, curr->y);
            }
        }

        // for (Node *curr = ll_alive->head; curr != NULL; curr = curr->next) {
        //     pixels[offset(curr->x, curr->y)] = BLACK;
        // }

        ll_clear(ll_alive);
        ll_alive->head = ll_alive_next->head;
        ll_alive_next->head = NULL;

        ll_clear(ll_candidates);
        memset(cells, 0, WIDTH * HEIGHT * sizeof(bool));
        memset(visited, 0, WIDTH * HEIGHT * sizeof(bool));

        EndDrawing();
    }

    free(cells);
    free(visited);
    ll_free(ll_alive);
    ll_free(ll_candidates);
    ll_free(ll_alive_next);
    UnloadImage(image);
    UnloadTexture(texture);
    CloseWindow(); // Close window and OpenGL context
    return 0;
}
