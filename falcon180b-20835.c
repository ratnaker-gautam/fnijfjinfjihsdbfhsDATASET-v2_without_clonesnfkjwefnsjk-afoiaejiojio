//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 30
#define DROPS 1000
#define THRESHOLD 3

int grid[HEIGHT][WIDTH];
int numDrops;

void initGrid() {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

void drawGrid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (grid[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int countNeighbors(int x, int y) {
    int count = 0;
    if (x > 0 && grid[x-1][y] == 1) count++;
    if (y > 0 && grid[x][y-1] == 1) count++;
    if (x < HEIGHT-1 && grid[x+1][y] == 1) count++;
    if (y < WIDTH-1 && grid[x][y+1] == 1) count++;
    return count;
}

void percolate() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = countNeighbors(i, j);
            if (grid[i][j] == 1 && neighbors < THRESHOLD) {
                grid[i][j] = 0;
            } else if (grid[i][j] == 0 && neighbors >= THRESHOLD) {
                grid[i][j] = 1;
                numDrops--;
            }
        }
    }
}

int main() {
    initGrid();
    drawGrid();
    int drops = DROPS;
    while (drops > 0 && numDrops > 0) {
        int x = rand() % HEIGHT;
        int y = rand() % WIDTH;
        if (grid[x][y] == 0) {
            grid[x][y] = 1;
            numDrops++;
        }
        drops--;
    }
    printf("Simulation complete.\n");
    return 0;
}