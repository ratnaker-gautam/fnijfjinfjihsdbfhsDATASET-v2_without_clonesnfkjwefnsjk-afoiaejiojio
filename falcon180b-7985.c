//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100
#define DROP 0.5

int grid[SIZE][SIZE];
int num_dropped = 0;

void init() {
    int i, j;

    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            grid[i][j] = 0;
        }
    }
}

void drop() {
    int i = rand() % SIZE;
    int j = rand() % SIZE;

    if(grid[i][j] == 0 && j > 0 && grid[i][j-1] == 1) {
        grid[i][j] = 1;
        num_dropped++;
    }
}

void print_grid() {
    int i, j;

    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            if(grid[i][j] == 1) {
                printf("*");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    init();

    int i;

    for(i = 0; i < 1000; i++) {
        drop();
    }

    printf("Dropped %d balls\n", num_dropped);

    print_grid();

    return 0;
}