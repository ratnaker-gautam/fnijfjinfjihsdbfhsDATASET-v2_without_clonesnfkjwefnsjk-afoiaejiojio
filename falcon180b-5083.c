//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROW 20
#define COL 30
#define P 0.5
#define N 6

int grid[ROW][COL];
int count = 0;
int x, y;

void createGrid() {
    srand(time(0));
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

void displayGrid() {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            if (grid[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int checkNeighbors(int i, int j) {
    int count = 0;
    if (i > 0 && grid[i-1][j] == 1) {
        count++;
    }
    if (i < ROW-1 && grid[i+1][j] == 1) {
        count++;
    }
    if (j > 0 && grid[i][j-1] == 1) {
        count++;
    }
    if (j < COL-1 && grid[i][j+1] == 1) {
        count++;
    }
    return count;
}

int percolate(int x, int y) {
    int neighbors = checkNeighbors(x, y);
    if (neighbors == 0) {
        grid[x][y] = 0;
        count--;
    } else if (neighbors == 1 && grid[x][y] == 1) {
        grid[x][y] = 2;
    } else if (neighbors >= N && grid[x][y] == 0) {
        grid[x][y] = 1;
        count++;
    }
    return neighbors;
}

int main() {
    createGrid();
    displayGrid();
    while (count < 100) {
        int x = rand() % ROW;
        int y = rand() % COL;
        percolate(x, y);
        displayGrid();
        printf("Number of Sites: %d\n", count);
        fflush(stdout);
        usleep(50000);
    }
    return 0;
}