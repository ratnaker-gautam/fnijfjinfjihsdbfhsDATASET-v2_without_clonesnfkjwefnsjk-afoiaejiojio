//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 40
#define DROPS 1000
#define THRESHOLD 3

int grid[HEIGHT][WIDTH];
int drops = 0;

void init() {
    srand(time(NULL));
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            grid[i][j] = (rand() % 2)? 1 : 0;
        }
    }
}

void draw() {
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            if(grid[i][j]) {
                printf("#");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

void percolate() {
    int x, y;
    for(int i = 0; i < DROPS; i++) {
        x = rand() % HEIGHT;
        y = rand() % WIDTH;
        if(grid[x][y]) {
            int count = 0;
            if(x > 0 && grid[x-1][y]) count++;
            if(x < HEIGHT-1 && grid[x+1][y]) count++;
            if(y > 0 && grid[x][y-1]) count++;
            if(y < WIDTH-1 && grid[x][y+1]) count++;

            if(count >= THRESHOLD) {
                grid[x][y] = 0;
            }
        } else {
            grid[x][y] = 1;
        }
    }
    drops++;
}

int main() {
    init();
    while(drops < DROPS) {
        percolate();
        draw();
    }
    return 0;
}