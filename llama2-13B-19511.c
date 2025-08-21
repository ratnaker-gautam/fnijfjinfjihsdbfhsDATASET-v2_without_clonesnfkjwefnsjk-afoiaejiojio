//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 1024
#define HEIGHT 1024

typedef struct {
    int x;
    int y;
    int alive;
} cell_t;

cell_t grid[WIDTH * HEIGHT];

void init_grid(void) {
    int i, j;

    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            grid[i * HEIGHT + j].x = i;
            grid[i * HEIGHT + j].y = j;
            grid[i * HEIGHT + j].alive = (rand() % 2) ? 1 : 0;
        }
    }
}

void update_grid(void) {
    int i, j, next_alive;

    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            next_alive = 0;

            if (grid[i * HEIGHT + j].alive) {
                if (i - 1 >= 0 && grid[i * HEIGHT + j].alive) {
                    next_alive |= 2;
                }
                if (i + 1 < WIDTH && grid[i * HEIGHT + j].alive) {
                    next_alive |= 4;
                }
                if (j - 1 >= 0 && grid[i * HEIGHT + j].alive) {
                    next_alive |= 1;
                }
                if (j + 1 < HEIGHT && grid[i * HEIGHT + j].alive) {
                    next_alive |= 8;
                }
            }

            grid[i * HEIGHT + j].alive = next_alive;
        }
    }
}

void draw_grid(void) {
    int i, j;

    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            if (grid[i * HEIGHT + j].alive) {
                printf("O ");
            } else {
                printf(" . ");
            }
        }
        printf("\n");
    }
}

int main(void) {
    init_grid();

    for (int generation = 0; generation < 100; generation++) {
        update_grid();
        draw_grid();
    }

    return 0;
}