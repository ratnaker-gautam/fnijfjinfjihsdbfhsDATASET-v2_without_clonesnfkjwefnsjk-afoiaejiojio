//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 30
#define DROPS 5000
#define THRESHOLD 3

void init(int grid[HEIGHT][WIDTH]) {
    for(int i = 0; i < HEIGHT; ++i) {
        for(int j = 0; j < WIDTH; ++j) {
            grid[i][j] = 0;
        }
    }
}

void print_grid(int grid[HEIGHT][WIDTH]) {
    for(int i = 0; i < HEIGHT; ++i) {
        for(int j = 0; j < WIDTH; ++j) {
            if(grid[i][j] == 1) {
                printf("*");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

void percolate(int grid[HEIGHT][WIDTH]) {
    int count = 0;
    while(count < DROPS) {
        int i = rand() % HEIGHT;
        int j = rand() % WIDTH;
        if(grid[i][j] == 0 && count < DROPS) {
            grid[i][j] = 1;
            ++count;
        }
    }
}

int main() {
    srand(time(0));
    int grid[HEIGHT][WIDTH];
    init(grid);

    for(int k = 0; k < 10; ++k) {
        percolate(grid);
        print_grid(grid);
    }

    return 0;
}