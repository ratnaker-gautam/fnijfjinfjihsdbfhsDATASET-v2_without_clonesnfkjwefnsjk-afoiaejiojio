//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 20
#define DROPS 100
#define THRESHOLD 0.5

int grid[HEIGHT][WIDTH];
int count = 0;

void init() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = 0;
        }
    }
}

void percolate() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j] == 1) {
                if (i > 0 && grid[i-1][j] == 0) {
                    grid[i-1][j] = 1;
                    count++;
                }
                if (i < HEIGHT-1 && grid[i+1][j] == 0) {
                    grid[i+1][j] = 1;
                    count++;
                }
                if (j > 0 && grid[i][j-1] == 0) {
                    grid[i][j-1] = 1;
                    count++;
                }
                if (j < WIDTH-1 && grid[i][j+1] == 0) {
                    grid[i][j+1] = 1;
                    count++;
                }
            }
        }
    }
}

void printGrid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j] == 1) {
                printf("X");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int main(int argc, char** argv) {
    srand(time(NULL));
    init();
    for (int i = 0; i < DROPS; i++) {
        int x = rand() % HEIGHT;
        int y = rand() % WIDTH;
        if (grid[x][y] == 0) {
            grid[x][y] = 1;
            count++;
        }
    }
    printf("Initial grid:\n");
    printGrid();
    while (count < THRESHOLD * (HEIGHT * WIDTH)) {
        percolate();
    }
    printf("Final grid:\n");
    printGrid();
    return 0;
}