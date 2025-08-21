//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600

typedef struct cell {
    int x;
    int y;
    int alive;
} cell_t;

cell_t grid[WIDTH * HEIGHT];
int generation = 0;

void init_grid() {
    int i, j;

    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            grid[i * HEIGHT + j].x = i;
            grid[i * HEIGHT + j].y = j;
            grid[i * HEIGHT + j].alive = (i + j) % 2;
        }
    }
}

void update_grid() {
    int i, j, alive_neighbors = 0;

    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            int alive = grid[i * HEIGHT + j].alive;

            if (alive) {
                alive_neighbors = 0;

                for (int k = -1; k <= 1; k++) {
                    for (int l = -1; l <= 1; l++) {
                        if (k == 0 || l == 0 || i + k < 0 || j + l < 0 || i + k >= WIDTH || j + l >= HEIGHT)
                            continue;

                        if (grid[i + k * HEIGHT + j + l].alive)
                            alive_neighbors++;
                    }
                }

                if (alive_neighbors < 2 && alive_neighbors > 0)
                    grid[i * HEIGHT + j].alive = 0;
                else if (alive_neighbors > 3)
                    grid[i * HEIGHT + j].alive = 1;
                else
                    grid[i * HEIGHT + j].alive = alive;
            }
        }
    }
}

void draw_grid() {
    int i, j;

    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            if (grid[i * HEIGHT + j].alive) {
                printf("O ");
            } else {
                printf("_ ");
            }
        }
        printf("\n");
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    init_grid();

    while (1) {
        update_grid();
        draw_grid();
        generation++;

        if (generation % 100 == 0) {
            printf("Generation %d\n", generation);
        }
    }

    return 0;
}