//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define NEIGHBORS 8

int grid[ROWS][COLS];

void initialize() {
    int i, j;
    srand(time(0));
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

void print_grid() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

int count_neighbors(int x, int y) {
    int count = 0;
    int i, j;
    for (i = -1; i <= 1; i++) {
        for (j = -1; j <= 1; j++) {
            if (i == 0 && j == 0)
                continue;
            int nx = x + i, ny = y + j;
            if (nx >= 0 && nx < ROWS && ny >= 0 && ny < COLS) {
                count += grid[nx][ny];
            }
        }
    }
    return count;
}

void next_generation() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            int neighbors = count_neighbors(i, j);
            if (grid[i][j] == 1 && (neighbors < 2 || neighbors > 3))
                grid[i][j] = 0;
            else if (grid[i][j] == 0 && neighbors == 3)
                grid[i][j] = 1;
        }
    }
}

int main() {
    initialize();
    int generation = 0;
    while (1) {
        printf("Generation %d:\n", generation);
        print_grid();
        next_generation();
        generation++;
        if (generation == 500)
            break;
        usleep(100000); // Pause for 100ms
    }
    return 0;
}