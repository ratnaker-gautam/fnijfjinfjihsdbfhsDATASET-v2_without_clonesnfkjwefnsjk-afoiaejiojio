//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 50
#define MAX_ATTEMPTS 1000

int grid[SIZE][SIZE];
int top, bottom, left, right;
int num_attempts = 0;

void init_grid() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = 0;
        }
    }
}

void set_boundaries() {
    top = 0;
    bottom = SIZE - 1;
    left = 0;
    right = SIZE - 1;
}

void print_grid() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (grid[i][j] == 1) {
                printf("*");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

void percolate() {
    int x, y;
    for (int i = 0; i < MAX_ATTEMPTS; i++) {
        x = rand() % SIZE;
        y = rand() % SIZE;
        if (grid[x][y] == 0) {
            grid[x][y] = 1;
            num_attempts++;
        }
    }
}

int main() {
    srand(time(NULL));
    init_grid();
    set_boundaries();
    percolate();
    print_grid();
    printf("Number of attempts: %d\n", num_attempts);
    return 0;
}