//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 30
#define COLS 50
#define NEIGHBORS 8

char grid[ROWS][COLS];

void init_grid() {
    srand(time(NULL));

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = rand() % 2 == 0? '.' : '*';
        }
    }
}

void print_grid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
}

void next_generation() {
    char new_grid[ROWS][COLS];

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int alive_neighbors = 0;

            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if ((i + k >= 0 && i + k < ROWS) && (j + l >= 0 && j + l < COLS)) {
                        alive_neighbors += grid[i + k][j + l] == '*'? 1 : 0;
                    }
                }
            }

            if (grid[i][j] == '*') {
                if (alive_neighbors < 2 || alive_neighbors > 3) {
                    new_grid[i][j] = '.';
                } else {
                    new_grid[i][j] = '*';
                }
            } else {
                if (alive_neighbors == 3) {
                    new_grid[i][j] = '*';
                } else {
                    new_grid[i][j] = '.';
                }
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
    init_grid();

    while (1) {
        print_grid();
        next_generation();
        usleep(500000); // Change the sleep time to adjust the speed of the game
    }

    return 0;
}