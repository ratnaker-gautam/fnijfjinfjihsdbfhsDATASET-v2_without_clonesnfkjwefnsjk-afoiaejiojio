//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 20
#define DROPS 1000
#define BOUND 3

int grid[SIZE][SIZE];
int drops;
int bound;

void init() {
    srand(time(NULL));
    for(int i=0; i<SIZE; i++) {
        for(int j=0; j<SIZE; j++) {
            grid[i][j] = rand()%2;
        }
    }
    drops = DROPS;
    bound = BOUND;
}

void draw() {
    for(int i=0; i<SIZE; i++) {
        for(int j=0; j<SIZE; j++) {
            if(grid[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int count_neighbors(int x, int y) {
    int count = 0;
    if(x > 0 && grid[x-1][y] == 1) count++;
    if(x < SIZE-1 && grid[x+1][y] == 1) count++;
    if(y > 0 && grid[x][y-1] == 1) count++;
    if(y < SIZE-1 && grid[x][y+1] == 1) count++;
    return count;
}

void percolate() {
    int x, y;
    for(int i=0; i<drops; i++) {
        x = rand()%SIZE;
        y = rand()%SIZE;
        if(grid[x][y] == 0 && count_neighbors(x, y) == bound) {
            grid[x][y] = 1;
        }
    }
}

int main() {
    init();
    draw();
    percolate();
    draw();
    return 0;
}