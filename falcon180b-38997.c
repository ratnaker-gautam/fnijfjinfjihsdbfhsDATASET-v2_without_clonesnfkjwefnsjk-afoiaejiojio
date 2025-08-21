//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 30
#define GRID_SIZE (WIDTH * HEIGHT)

enum {
    DEAD = 0,
    ALIVE = 1
};

int grid[GRID_SIZE] = {0};

void init_grid() {
    srand(time(NULL));
    int count = 0;
    for (int i = 0; i < GRID_SIZE; i++) {
        if (count < GRID_SIZE / 2) {
            grid[i] = ALIVE;
            count++;
        } else {
            grid[i] = DEAD;
        }
    }
}

void print_grid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i * WIDTH + j] == ALIVE) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void next_generation() {
    int new_grid[GRID_SIZE] = {0};
    for (int i = 0; i < GRID_SIZE; i++) {
        int live_neighbors = 0;
        for (int j = -1; j <= 1; j++) {
            for (int k = -1; k <= 1; k++) {
                if (j == 0 && k == 0)
                    continue;
                int neighbor_index = (i + j * WIDTH + k) % GRID_SIZE;
                live_neighbors += grid[neighbor_index] == ALIVE;
            }
        }
        if (grid[i] == ALIVE && (live_neighbors < 2 || live_neighbors > 3)) {
            new_grid[i] = DEAD;
        } else if (grid[i] == DEAD && live_neighbors == 3) {
            new_grid[i] = ALIVE;
        } else {
            new_grid[i] = grid[i];
        }
    }
    for (int i = 0; i < GRID_SIZE; i++) {
        grid[i] = new_grid[i];
    }
}

int main() {
    init_grid();
    int generation = 0;
    while (1) {
        print_grid();
        printf("Generation: %d\n", generation++);
        next_generation();
        usleep(100000); // Sleep for 100ms
    }
    return 0;
}