//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 100
#define COLS 100
#define NEIGHBORS 8
#define ALIVE 1
#define DEAD 0

int grid[ROWS][COLS];

void init() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

void print_grid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == ALIVE) {
                printf("#");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int count_neighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if ((i!= 0 || j!= 0) && grid[(x + i + ROWS) % ROWS][(y + j + COLS) % COLS] == ALIVE) {
                count++;
            }
        }
    }
    return count;
}

void next_generation() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int neighbors = count_neighbors(i, j);
            if (grid[i][j] == ALIVE && (neighbors < 2 || neighbors > 3)) {
                grid[i][j] = DEAD;
            } else if (grid[i][j] == DEAD && neighbors == 3) {
                grid[i][j] = ALIVE;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    init();
    int iterations = 0;
    while (iterations < 100) {
        print_grid();
        next_generation();
        iterations++;
        sleep(1);
    }
    return 0;
}