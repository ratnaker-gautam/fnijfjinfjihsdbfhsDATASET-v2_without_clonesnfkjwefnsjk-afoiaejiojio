//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 30
#define DROPS 1000
#define THRESHOLD 3

int grid[HEIGHT][WIDTH];
int count = 0;

void init() {
    srand(time(0));
    for(int i=0; i<HEIGHT; i++) {
        for(int j=0; j<WIDTH; j++) {
            grid[i][j] = 0;
        }
    }
}

void createBorder() {
    for(int i=0; i<HEIGHT; i++) {
        grid[i][0] = 1;
        grid[i][WIDTH-1] = 1;
    }
    for(int j=0; j<WIDTH; j++) {
        grid[0][j] = 1;
        grid[HEIGHT-1][j] = 1;
    }
}

void percolate() {
    int x, y;
    for(int i=0; i<DROPS; i++) {
        x = rand() % HEIGHT;
        y = rand() % WIDTH;
        if(grid[x][y] == 0 && count < THRESHOLD) {
            grid[x][y] = 1;
            count++;
        }
    }
}

void printGrid() {
    for(int i=0; i<HEIGHT; i++) {
        for(int j=0; j<WIDTH; j++) {
            if(grid[i][j] == 1) {
                printf("X");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int main() {
    init();
    createBorder();
    percolate();
    printGrid();
    return 0;
}