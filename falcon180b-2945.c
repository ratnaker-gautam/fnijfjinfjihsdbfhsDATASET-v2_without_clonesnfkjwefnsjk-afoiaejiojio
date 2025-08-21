//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 50
#define BORDER 2
#define NEIGHBORS 8

int grid[ROWS][COLS];

void init() {
    srand(time(NULL));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

void print_grid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

int count_neighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0)
                continue;
            int nx = x + i;
            int ny = y + j;
            if (nx >= 0 && nx < ROWS && ny >= 0 && ny < COLS) {
                count += grid[nx][ny];
            }
        }
    }
    return count;
}

void next_generation() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int neighbors = count_neighbors(i, j);
            if (grid[i][j] == 1) {
                if (neighbors < 2)
                    grid[i][j] = 0;
                else if (neighbors == 2 || neighbors == 3)
                    grid[i][j] = 1;
                else
                    grid[i][j] = 0;
            } else {
                if (neighbors == 3)
                    grid[i][j] = 1;
                else
                    grid[i][j] = 0;
            }
        }
    }
}

int main() {
    init();
    int generation = 0;
    while (1) {
        print_grid();
        next_generation();
        generation++;
        if (generation == 10)
            break;
        usleep(500000);
    }
    return 0;
}