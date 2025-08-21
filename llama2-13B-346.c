//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 100
#define HEIGHT 100

typedef struct {
    int x;
    int y;
    int alive;
} cell_t;

cell_t grid[WIDTH][HEIGHT];
int generation = 0;

void init_grid() {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            grid[i][j].x = i * 10;
            grid[i][j].y = j * 10;
            grid[i][j].alive = (rand() % 2) ? 1 : 0;
        }
    }
}

void draw_grid() {
    int i, j;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            if (grid[i][j].alive) {
                printf("O");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

void update_grid() {
    int i, j, next_alive = 0;
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            if (grid[i][j].alive) {
                next_alive |= (grid[i][j].x + grid[i][j].y) % 2;
            }
        }
    }
    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            if (next_alive & (1 << (i * HEIGHT + j))) {
                grid[i][j].alive = 1;
            } else {
                grid[i][j].alive = 0;
            }
        }
    }
}

int main() {
    init_grid();
    draw_grid();
    for (int i = 0; i < 100; i++) {
        update_grid();
        draw_grid();
    }
    return 0;
}