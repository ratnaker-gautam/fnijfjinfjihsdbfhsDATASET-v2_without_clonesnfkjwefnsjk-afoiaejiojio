//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 30
#define DROPS 1000
#define THRESHOLD 0.5

int grid[HEIGHT][WIDTH];
int numDrops;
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
            if (grid[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int countNeighbors(int row, int col) {
    int count = 0;
    for (int i = row - 1; i <= row + 1; i++) {
        for (int j = col - 1; j <= col + 1; j++) {
            if ((i >= 0 && i < HEIGHT) && (j >= 0 && j < WIDTH)) {
                if (grid[i][j] == 1) {
                    count++;
                }
            }
        }
    }
    return count;
}

void percolate(int row, int col) {
    if (row < 0 || row >= HEIGHT || col < 0 || col >= WIDTH) {
        return;
    }

    if (grid[row][col] == 1) {
        grid[row][col] = 2;
        numDrops++;
    }
}

int main() {
    initGrid();
    printGrid();

    int drops = 0;
    while (drops < DROPS) {
        int row = rand() % HEIGHT;
        int col = rand() % WIDTH;

        if (grid[row][col] == 0) {
            grid[row][col] = 1;
            drops++;
        }
    }

    printGrid();

    printf("Number of drops: %d\n", numDrops);
    printf("Percolation threshold: %.2f\n", threshold);

    return 0;
}