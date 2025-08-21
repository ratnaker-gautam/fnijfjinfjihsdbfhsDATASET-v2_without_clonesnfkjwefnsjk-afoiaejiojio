//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 50
#define DROPS 1000

int grid[SIZE][SIZE];
int drops;

void init() {
    int i, j;
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            grid[i][j] = 0;
        }
    }
    drops = 0;
}

void percolate() {
    int i, j, k;
    for(i = 0; i < SIZE; i++) {
        if(grid[i][0] == 1) {
            for(j = 0; j < SIZE; j++) {
                grid[i][j] = 1;
            }
        }
    }
    for(i = 0; i < SIZE; i++) {
        if(grid[0][i] == 1) {
            for(j = 0; j < SIZE; j++) {
                grid[j][i] = 1;
            }
        }
    }
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            if(grid[i][j] == 1) {
                if(i > 0 && grid[i-1][j] == 0) {
                    grid[i-1][j] = 1;
                }
                if(i < SIZE-1 && grid[i+1][j] == 0) {
                    grid[i+1][j] = 1;
                }
                if(j > 0 && grid[i][j-1] == 0) {
                    grid[i][j-1] = 1;
                }
                if(j < SIZE-1 && grid[i][j+1] == 0) {
                    grid[i][j+1] = 1;
                }
            }
        }
    }
}

void display() {
    int i, j;
    for(i = 0; i < SIZE; i++) {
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
    int i, j;
    srand(time(NULL));
    init();
    for(i = 0; i < DROPS; i++) {
        int x = rand() % SIZE;
        int y = rand() % SIZE;
        if(grid[x][y] == 0) {
            grid[x][y] = 1;
            drops++;
        }
    }
    printf("Drops: %d\n", drops);
    percolate();
    display();
    return 0;
}