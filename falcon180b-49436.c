//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 40
#define DROPS 1000
#define THRESHOLD 3

int grid[HEIGHT][WIDTH];
int drops;

void init() {
    srand(time(0));
    for(int i=0; i<HEIGHT; i++) {
        for(int j=0; j<WIDTH; j++) {
            grid[i][j] = 0;
        }
    }
    drops = 0;
}

void draw() {
    for(int i=0; i<HEIGHT; i++) {
        for(int j=0; j<WIDTH; j++) {
            if(grid[i][j] == 1) {
                printf("#");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

void percolate() {
    int x, y, count = 0;
    while(count < THRESHOLD) {
        x = rand() % HEIGHT;
        y = rand() % WIDTH;
        if(grid[x][y] == 0 && grid[x][y+1] == 1) {
            grid[x][y] = 1;
            grid[x][y+1] = 0;
            count++;
        }
    }
}

void simulate() {
    init();
    int x, y;
    while(drops < DROPS) {
        x = rand() % HEIGHT;
        y = rand() % WIDTH;
        if(grid[x][y] == 0) {
            grid[x][y] = 1;
            drops++;
        }
    }
    while(drops > 0) {
        draw();
        percolate();
        drops--;
    }
}

int main() {
    simulate();
    return 0;
}