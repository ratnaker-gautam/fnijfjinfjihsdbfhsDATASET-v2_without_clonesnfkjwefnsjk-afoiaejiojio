//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define CELL_SIZE 10
#define GRID_SIZE 100

typedef struct cell {
    int x;
    int y;
    int alive;
} cell_t;

cell_t grid[GRID_SIZE][GRID_SIZE];

void init_grid() {
    int i, j;
    for (i = 0; i < GRID_SIZE; i++) {
        for (j = 0; j < GRID_SIZE; j++) {
            grid[i][j].x = i * CELL_SIZE;
            grid[i][j].y = j * CELL_SIZE;
            grid[i][j].alive = rand() % 2;
        }
    }
}

void update_grid() {
    int i, j;
    for (i = 0; i < GRID_SIZE; i++) {
        for (j = 0; j < GRID_SIZE; j++) {
            if (grid[i][j].alive) {
                if (check_neighbors(i, j) > 2) {
                    grid[i][j].alive = 0;
                } else if (check_neighbors(i, j) < 3) {
                    grid[i][j].alive = 1;
                }
            }
        }
    }
}

int check_neighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (x + i >= 0 && x + i < GRID_SIZE && y + j >= 0 && y + j < GRID_SIZE) {
                if (grid[x + i][y + j].alive) {
                    count++;
                }
            }
        }
    }
    return count;
}

void draw_grid() {
    int i, j;
    for (i = 0; i < GRID_SIZE; i++) {
        for (j = 0; j < GRID_SIZE; j++) {
            if (grid[i][j].alive) {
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
        printf("Generation %d\n", i + 1);
    }
    return 0;
}