//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 50
#define COLS 50

typedef struct {
    int row;
    int col;
    int age;
} Cell;

Cell grid[ROWS][COLS];

void init() {
    srand(time(NULL));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j].row = i;
            grid[i][j].col = j;
            grid[i][j].age = rand() % 100;
        }
    }
}

void print_grid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", grid[i][j].age);
        }
        printf("\n");
    }
}

void next_generation() {
    int live_neighbors;
    Cell new_grid[ROWS][COLS];

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            live_neighbors = 0;

            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if ((k!= 0 || l!= 0) && (i + k >= 0 && i + k < ROWS) && (j + l >= 0 && j + l < COLS)) {
                        live_neighbors += grid[i + k][j + l].age;
                    }
                }
            }

            if (grid[i][j].age == 0) {
                if (live_neighbors == 3) {
                    new_grid[i][j].age = 1;
                }
            } else if (live_neighbors < 2 || live_neighbors > 3) {
                new_grid[i][j].age = 0;
            } else {
                new_grid[i][j].age = grid[i][j].age;
            }
        }
    }

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = new_grid[i][j];
        }
    }
}

int main() {
    init();
    int generation = 0;

    while (1) {
        print_grid();
        printf("Generation %d\n", generation++);
        next_generation();
        usleep(100000);
    }

    return 0;
}