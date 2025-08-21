//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100
#define DROPS 500

int grid[SIZE][SIZE];
int top = 0;
int bottom = 0;

void init() {
    int i, j;
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            grid[i][j] = 0;
        }
    }
    grid[0][0] = 1;
    top = 0;
    bottom = 0;
}

void percolate() {
    int x, y, count = 0;
    for(y = 0; y < SIZE; y++) {
        if(grid[0][y] == 1) {
            count++;
            for(x = 0; x < SIZE; x++) {
                grid[x][y] = 1;
            }
        }
    }
    if(count > 0) {
        for(x = 0; x < SIZE; x++) {
            if(grid[x][bottom] == 1) {
                bottom++;
            }
        }
    }
}

void display() {
    int i, j;
    for(i = top; i <= bottom; i++) {
        for(j = 0; j < SIZE; j++) {
            if(grid[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    init();
    int i;
    for(i = 0; i < DROPS; i++) {
        int x = rand() % SIZE;
        int y = rand() % SIZE;
        if(y == 0 && grid[x][y] == 0) {
            grid[x][y] = 1;
            percolate();
        }
    }
    display();
    return 0;
}