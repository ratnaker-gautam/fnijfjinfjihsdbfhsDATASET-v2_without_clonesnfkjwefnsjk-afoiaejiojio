//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define DROPS 200

int grid[HEIGHT][WIDTH];
int drops[DROPS];
int count = 0;

void initGrid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = 0;
        }
    }
}

void initDrops() {
    srand(time(NULL));
    for (int i = 0; i < DROPS; i++) {
        drops[i] = rand() % HEIGHT;
    }
}

void percolate() {
    for (int i = 0; i < DROPS; i++) {
        int x = drops[i];
        int y = rand() % WIDTH;
        if (grid[x][y] == 0) {
            grid[x][y] = 1;
            count++;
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
    printf("\n%d drops percolated.\n", count);
}

int main() {
    initGrid();
    initDrops();
    percolate();
    printGrid();

    return 0;
}