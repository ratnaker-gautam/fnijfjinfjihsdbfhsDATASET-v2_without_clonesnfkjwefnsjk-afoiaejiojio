//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 50 // size of the grid
#define DROP_RATE 0.5 // probability of a site being occupied
#define DROP_NUM 1000 // number of drops

int grid[SIZE][SIZE]; // the grid
int num_occupied; // number of occupied sites

void init_grid() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = 0;
        }
    }
    num_occupied = 0;
}

void drop(int i, int j) {
    if (i < 0 || i >= SIZE || j < 0 || j >= SIZE) {
        return;
    }
    if (grid[i][j] == 0 && rand() / (RAND_MAX + 1.0) < DROP_RATE) {
        grid[i][j] = 1;
        num_occupied++;
    }
}

void percolate() {
    int top = 0, bottom = SIZE - 1;
    while (top < bottom) {
        for (int i = 0; i < SIZE; i++) {
            grid[top][i] = grid[bottom][i] = 0;
        }
        for (int j = 0; j < SIZE; j++) {
            grid[j][top] = grid[j][bottom] = 0;
        }
        for (int k = top + 1; k < bottom; k++) {
            for (int i = 0; i < SIZE; i++) {
                if (grid[k - 1][i] == 1) {
                    grid[k][i] = 1;
                }
            }
        }
        top++;
        bottom--;
    }
}

int main() {
    srand(time(NULL));
    init_grid();
    for (int i = 0; i < DROP_NUM; i++) {
        int x = rand() % SIZE;
        int y = rand() % SIZE;
        drop(x, y);
    }
    percolate();
    printf("Number of occupied sites: %d\n", num_occupied);
    return 0;
}