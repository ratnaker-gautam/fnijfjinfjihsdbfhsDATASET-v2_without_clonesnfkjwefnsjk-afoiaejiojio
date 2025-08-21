//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 30 // size of the grid
#define ALIVE 1 // alive cell
#define DEAD 0 // dead cell

int grid[SIZE][SIZE]; // the grid

void init() {
    int i, j;
    srand(time(0)); // seed the random number generator

    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            grid[i][j] = rand() % 2; // randomly assign alive or dead
        }
    }
}

void print_grid() {
    int i, j;

    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (grid[i][j] == ALIVE) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void next_gen() {
    int i, j, count;
    int new_grid[SIZE][SIZE];

    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            count = 0;

            if (i > 0 && grid[i-1][j] == ALIVE) {
                count++;
            }

            if (i < SIZE - 1 && grid[i+1][j] == ALIVE) {
                count++;
            }

            if (j > 0 && grid[i][j-1] == ALIVE) {
                count++;
            }

            if (j < SIZE - 1 && grid[i][j+1] == ALIVE) {
                count++;
            }

            if (count == 1) {
                new_grid[i][j] = DEAD;
            } else if (count == 2 || count == 3) {
                new_grid[i][j] = ALIVE;
            } else {
                new_grid[i][j] = DEAD;
            }
        }
    }

    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            grid[i][j] = new_grid[i][j];
        }
    }
}

int main() {
    init();

    int gen = 0;

    while (1) {
        print_grid();
        printf("Generation %d\n", gen);
        gen++;

        next_gen();

        usleep(100000); // sleep for 100ms
    }

    return 0;
}