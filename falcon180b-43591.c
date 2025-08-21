//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 10
#define WIDTH 10
#define DROPS 1000

int grid[HEIGHT][WIDTH];
int num_dropped = 0;

void init_grid() {
    for(int i=0; i<HEIGHT; i++) {
        for(int j=0; j<WIDTH; j++) {
            grid[i][j] = 0;
        }
    }
}

void print_grid() {
    for(int i=0; i<HEIGHT; i++) {
        for(int j=0; j<WIDTH; j++) {
            if(grid[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void percolate() {
    int x, y, count = 0;
    while(count < DROPS) {
        x = rand() % HEIGHT;
        y = rand() % WIDTH;
        if(grid[x][y] == 0) {
            grid[x][y] = 1;
            count++;
        }
    }
}

int main() {
    srand(time(NULL));
    init_grid();
    percolate();
    print_grid();
    return 0;
}