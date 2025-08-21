//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 30
#define DROPS 1000
#define THRESHOLD 0.5

int grid[HEIGHT][WIDTH];
int drops;
double threshold;

void initGrid() {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

void printGrid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

void percolate() {
    int x, y, count = 0;
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j] == 1) {
                count++;
            }
        }
    }
    if (count >= THRESHOLD * DROPS) {
        printf("Percolation Occurred at Drop %d\n", drops);
        exit(0);
    }
}

int main() {
    initGrid();
    printGrid();
    drops = 0;
    while (drops < DROPS) {
        int x, y;
        do {
            x = rand() % HEIGHT;
            y = rand() % WIDTH;
        } while (grid[x][y] == 1);
        grid[x][y] = 1;
        drops++;
        printGrid();
        percolate();
    }
    printf("No Percolation Occurred\n");
    return 0;
}