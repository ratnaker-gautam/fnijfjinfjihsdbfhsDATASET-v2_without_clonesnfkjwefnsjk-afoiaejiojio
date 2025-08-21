//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define WIDTH 100
#define HEIGHT 100

typedef struct {
    int x;
    int y;
    int alive;
} cell_t;

cell_t grid[WIDTH * HEIGHT];

void init_grid() {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            grid[i * HEIGHT + j].x = i;
            grid[i * HEIGHT + j].y = j;
            grid[i * HEIGHT + j].alive = (rand() % 2) ? 1 : 0;
        }
    }
}

void update_grid() {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            int alive_neighbors = 0;
            if (i - 1 >= 0 && grid[i - 1 * HEIGHT + j].alive) alive_neighbors++;
            if (i + 1 < WIDTH && grid[i + 1 * HEIGHT + j].alive) alive_neighbors++;
            if (j - 1 >= 0 && grid[i * HEIGHT + j - 1].alive) alive_neighbors++;
            if (j + 1 < HEIGHT && grid[i * HEIGHT + j + 1].alive) alive_neighbors++;
            grid[i * HEIGHT + j].alive = (alive_neighbors >= 2) ? 1 : 0;
        }
    }
}

void draw_grid() {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            if (grid[i * HEIGHT + j].alive) {
                printf("O");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    init_grid();
    for (int i = 0; i < 100; i++) {
        update_grid();
        draw_grid();
    }
    return 0;
}