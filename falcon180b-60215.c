//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 30
#define DROPS 5000
#define THRESHOLD 3

int grid[HEIGHT][WIDTH];
int count = 0;

void init() {
    srand(time(NULL));
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

void draw() {
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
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
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            if(grid[i][j] == 1 && count < THRESHOLD) {
                grid[i][j] = 0;
                count++;
            }
        }
    }
}

void drop() {
    int x = rand() % WIDTH;
    int y = rand() % HEIGHT;
    if(grid[y][x] == 0) {
        grid[y][x] = 1;
        count++;
    }
}

int main() {
    init();
    draw();
    for(int i = 0; i < DROPS; i++) {
        drop();
        percolate();
        draw();
    }
    return 0;
}