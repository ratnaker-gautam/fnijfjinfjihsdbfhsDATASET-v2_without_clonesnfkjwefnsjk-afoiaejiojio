//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define SIZE 10
#define DROPS 100

int grid[SIZE][SIZE];
int num_occupied;

void init_grid() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            grid[i][j] = 0;
        }
    }
}

void display_grid() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (grid[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int count_neighbors(int x, int y) {
    int count = 0;
    if (x > 0 && grid[x-1][y] == 1) {
        count++;
    }
    if (x < SIZE-1 && grid[x+1][y] == 1) {
        count++;
    }
    if (y > 0 && grid[x][y-1] == 1) {
        count++;
    }
    if (y < SIZE-1 && grid[x][y+1] == 1) {
        count++;
    }
    return count;
}

int main() {
    srand(time(NULL));
    init_grid();
    for (int i = 0; i < DROPS; i++) {
        int x = rand() % SIZE;
        int y = rand() % SIZE;
        if (grid[x][y] == 0 && count_neighbors(x,y) == 1) {
            grid[x][y] = 1;
            num_occupied++;
        }
    }
    printf("Percolation started with %d drops\n", DROPS);
    while (num_occupied > 0) {
        int x = rand() % SIZE;
        int y = rand() % SIZE;
        if (grid[x][y] == 1) {
            int neighbors = count_neighbors(x,y);
            if (neighbors == 0 || neighbors == 1) {
                grid[x][y] = 0;
                num_occupied--;
            }
        }
    }
    printf("Percolation finished with %d occupied cells\n", num_occupied);
    return 0;
}