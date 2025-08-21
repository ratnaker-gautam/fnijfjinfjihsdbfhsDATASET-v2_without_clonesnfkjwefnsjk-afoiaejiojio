//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 100
#define CELL_SIZE 10
#define GENERATIONS 100

typedef struct cell {
    int x;
    int y;
    int state;
} cell_t;

cell_t grid[WIDTH][HEIGHT];

void init_grid(void) {
    int i, j;

    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            grid[i][j].x = i * CELL_SIZE;
            grid[i][j].y = j * CELL_SIZE;
            grid[i][j].state = (rand() % 2) - 1;
        }
    }
}

void update_grid(void) {
    int i, j, k;

    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            int neighbors = 0;

            for (k = -1; k <= 1; k++) {
                if (k == 0) continue;
                int x = grid[i][j].x + k * CELL_SIZE;
                int y = grid[i][j].y + k * CELL_SIZE;

                if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
                    if (grid[x][y].state == grid[i][j].state) {
                        neighbors++;
                    }
                }
            }

            if (neighbors < 2 || neighbors > 3) {
                grid[i][j].state = (grid[i][j].state == 1) ? 0 : 1;
            }
        }
    }
}

void draw_grid(void) {
    int i, j;

    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            printf("%d ", grid[i][j].state);
        }
        printf("\n");
    }
}

int main(void) {
    srand(time(NULL));
    init_grid();

    for (int i = 0; i < GENERATIONS; i++) {
        update_grid();
        draw_grid();
        printf("Generation %d\n", i + 1);
    }

    return 0;
}