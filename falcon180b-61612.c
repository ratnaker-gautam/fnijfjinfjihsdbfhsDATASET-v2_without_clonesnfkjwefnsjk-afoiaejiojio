//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 20
#define NUM_DROPS 5000
#define PROBABILITY 0.5

int grid[SIZE][SIZE];
int drops = 0;
int num_filled = 0;

void init_grid() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            grid[i][j] = 0;
        }
    }
}

void drop() {
    int i, j;
    i = rand() % SIZE;
    j = rand() % SIZE;
    if (grid[i][j] == 0 && rand() % 100 < PROBABILITY * 100) {
        grid[i][j] = 1;
        num_filled++;
    }
}

void print_grid() {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (grid[i][j] == 1) {
                printf("* ");
            } else {
                printf("- ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    init_grid();

    int i;
    for (i = 0; i < NUM_DROPS; i++) {
        drop();
        print_grid();
    }

    printf("Total drops: %d\n", drops);
    printf("Total filled: %d\n", num_filled);

    return 0;
}