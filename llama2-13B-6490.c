//LLAMA2-13B DATASET v1.0 Category: Game of Life ; Style: careful
#include <stdio.h>
#include <stdlib.h>

#define CELL_SIZE 10
#define GRID_SIZE (CELL_SIZE * CELL_SIZE)

typedef struct {
    int state; // 0: dead, 1: alive, 2: empty
    int neighbors; // number of alive neighbors
} cell_t;

cell_t grid[GRID_SIZE]; // 2D array to store the game grid
int alive_count = 0; // number of alive cells

void init_grid() {
    int i, j;

    for (i = 0; i < CELL_SIZE; i++) {
        for (j = 0; j < CELL_SIZE; j++) {
            grid[i * CELL_SIZE + j].state = (i + j) % 2 ? 1 : 0; // initialize cells with a 50% chance of being alive
            grid[i * CELL_SIZE + j].neighbors = 0;
        }
    }
}

void update_grid() {
    int i, j, k;

    for (i = 0; i < CELL_SIZE; i++) {
        for (j = 0; j < CELL_SIZE; j++) {
            k = i * CELL_SIZE + j;

            // count the number of alive neighbors
            grid[k].neighbors = 0;
            for (int dx = -1; dx <= 1; dx++) {
                for (int dy = -1; dy <= 1; dy++) {
                    if (dx == 0 && dy == 0) continue; // don't count the current cell
                    int x = i + dx;
                    int y = j + dy;
                    if (x >= 0 && x < CELL_SIZE && y >= 0 && y < CELL_SIZE) {
                        if (grid[x * CELL_SIZE + y].state == 1) {
                            grid[k].neighbors++;
                        }
                    }
                }
            }

            // apply the rules of the game
            if (grid[k].state == 1 && grid[k].neighbors < 2) {
                grid[k].state = 0; // if alive and has fewer than 2 alive neighbors, die
            } else if (grid[k].state == 0 && grid[k].neighbors >= 3) {
                grid[k].state = 1; // if dead and has exactly 3 alive neighbors, come to life
            }
        }
    }
}

void display_grid() {
    int i, j;

    for (i = 0; i < CELL_SIZE; i++) {
        for (j = 0; j < CELL_SIZE; j++) {
            if (grid[i * CELL_SIZE + j].state == 1) {
                printf("*");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
    printf("\n");
}

int main() {
    init_grid();
    for (int generation = 0; generation < 10; generation++) {
        update_grid();
        display_grid();
    }
    return 0;
}