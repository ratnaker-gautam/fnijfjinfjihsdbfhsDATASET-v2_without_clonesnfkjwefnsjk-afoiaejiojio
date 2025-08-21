//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 10
#define DROPS 100

int grid[ROWS][COLS] = {0};
int top = 0;
int left = 0;
int right = COLS-1;
int bottom = ROWS-1;

void init() {
    srand(time(NULL));
    for(int i=0; i<ROWS; i++) {
        for(int j=0; j<COLS; j++) {
            grid[i][j] = rand()%2;
        }
    }
}

void draw() {
    for(int i=0; i<ROWS; i++) {
        for(int j=0; j<COLS; j++) {
            if(grid[i][j] == 1) {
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
    if(x>0 && grid[x-1][y] == 1) count++;
    if(x<ROWS-1 && grid[x+1][y] == 1) count++;
    if(y>0 && grid[x][y-1] == 1) count++;
    if(y<COLS-1 && grid[x][y+1] == 1) count++;
    return count;
}

void percolate() {
    int x, y;
    for(int i=0; i<DROPS; i++) {
        x = rand()%ROWS;
        y = rand()%COLS;
        if(grid[x][y] == 0 && count_neighbors(x, y) == 1) {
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