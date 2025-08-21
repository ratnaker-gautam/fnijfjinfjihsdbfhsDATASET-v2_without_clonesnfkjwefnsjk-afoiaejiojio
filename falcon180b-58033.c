//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 30
#define COLS 80
#define POPULATION_DENSITY 0.5
#define NUM_NEIGHBORS 9

int grid[ROWS][COLS];
int next_grid[ROWS][COLS];

void init_grid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

void print_grid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c", grid[i][j]? '*' : '.');
        }
        printf("\n");
    }
}

int count_neighbors(int x, int y) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if ((i!= 0 || j!= 0) && (x + i >= 0 && x + i < ROWS) && (y + j >= 0 && y + j < COLS)) {
                count += grid[x + i][y + j];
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
                if (neighbors < 2) {
                    next_grid[i][j] = 0;
                } else if (neighbors > 3) {
                    next_grid[i][j] = 0;
                } else {
                    next_grid[i][j] = 1;
                }
            } else {
                if (neighbors == 3) {
                    next_grid[i][j] = 1;
                } else {
                    next_grid[i][j] = 0;
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));
    init_grid();
    int generation = 0;

    while (1) {
        print_grid();
        next_generation();
        generation++;

        if (generation % 100 == 0) {
            printf("Generation %d\n", generation);
        }

        system("clear");
        usleep(100000);
    }

    return 0;
}