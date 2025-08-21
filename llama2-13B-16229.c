//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600

typedef struct {
    int x;
    int y;
    int alive;
} cell_t;

typedef struct {
    cell_t cells[WIDTH * HEIGHT];
} grid_t;

void init_grid(grid_t *grid) {
    int i, j;

    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            grid->cells[i * HEIGHT + j].x = i;
            grid->cells[i * HEIGHT + j].y = j;
            grid->cells[i * HEIGHT + j].alive = 1;
        }
    }
}

void update_grid(grid_t *grid) {
    int i, j;

    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            if (grid->cells[i * HEIGHT + j].alive) {
                if (((i + j) % 2) == 0) {
                    grid->cells[i * HEIGHT + j].alive = 0;
                } else {
                    grid->cells[i * HEIGHT + j].alive = 1;
                }
            }
        }
    }
}

void draw_grid(grid_t *grid) {
    int i, j;

    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            if (grid->cells[i * HEIGHT + j].alive) {
                printf("O ");
            } else {
                printf("_ ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    grid_t grid;
    init_grid(&grid);

    for (int i = 0; i < 100; i++) {
        update_grid(&grid);
        draw_grid(&grid);
    }

    return 0;
}