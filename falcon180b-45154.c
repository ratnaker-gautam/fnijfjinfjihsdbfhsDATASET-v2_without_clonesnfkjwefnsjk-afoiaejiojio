//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10
#define DROPS 1000

int grid[SIZE][SIZE];
int drops;

void init() {
    srand(time(NULL));
    for(int i=0; i<SIZE; i++) {
        for(int j=0; j<SIZE; j++) {
            grid[i][j] = 0;
        }
    }
    drops = 0;
}

void printGrid() {
    for(int i=0; i<SIZE; i++) {
        for(int j=0; j<SIZE; j++) {
            if(grid[i][j] == 1) {
                printf("*");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

void percolate() {
    int x, y, count = 0;
    while(count < DROPS) {
        x = rand() % SIZE;
        y = rand() % SIZE;
        if(grid[x][y] == 0 && grid[x][y+1] == 1) {
            grid[x][y] = 1;
            grid[x][y+1] = 0;
            count++;
        }
    }
}

int main() {
    init();
    for(int i=0; i<DROPS; i++) {
        percolate();
        printGrid();
    }
    return 0;
}