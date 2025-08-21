//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 5000
#define THRESHOLD 3

int grid[ROWS][COLS];
int numDrops = 0;

void init() {
    srand(time(NULL));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

void draw() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == 1) {
                printf("X");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int countAdjDrops(int x, int y) {
    int count = 0;
    if (x > 0 && grid[x - 1][y] == 1) count++;
    if (x < COLS - 1 && grid[x + 1][y] == 1) count++;
    if (y > 0 && grid[x][y - 1] == 1) count++;
    if (y < ROWS - 1 && grid[x][y + 1] == 1) count++;
    return count;
}

void percolate() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == 1) {
                int adjCount = countAdjDrops(i, j);
                if (adjCount < THRESHOLD) {
                    grid[i][j] = 0;
                    numDrops++;
                }
            }
        }
    }
}

int main() {
    init();
    int drops = 0;
    while (numDrops < DROPS) {
        draw();
        percolate();
        drops++;
        if (drops == 10) {
            system("clear");
        }
    }
    printf("Simulation complete!\n");
    return 0;
}