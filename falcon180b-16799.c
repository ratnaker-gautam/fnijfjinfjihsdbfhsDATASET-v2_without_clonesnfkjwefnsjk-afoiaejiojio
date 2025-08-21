//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 25
#define DROPS 100

int grid[SIZE][SIZE];
int top = 0;
int bottom = SIZE - 1;
int left = 0;
int right = SIZE - 1;

void init() {
    srand(time(NULL));
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            grid[i][j] = rand() % 2;
        }
    }
    grid[0][0] = 1;
    grid[SIZE - 1][SIZE - 1] = 1;
}

void percolate() {
    for (int i = 0; i < DROPS; ++i) {
        int x = rand() % SIZE;
        int y = rand() % SIZE;
        if (grid[x][y] == 1) {
            grid[x][y] = 2;
        }
    }
}

void display() {
    for (int i = 0; i < SIZE; ++i) {
        for (int j = 0; j < SIZE; ++j) {
            if (grid[i][j] == 1) {
                printf("#");
            } else if (grid[i][j] == 2) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    init();
    display();
    for (int i = 0; i < DROPS; ++i) {
        percolate();
        display();
    }
    return 0;
}