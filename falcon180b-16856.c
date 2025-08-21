//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 1000
#define THRESHOLD 0.5

int grid[ROWS][COLS];
int drops = 0;

void init() {
    srand(time(NULL));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = rand() % 2;
        }
    }
}

void display() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == 1) {
                printf("*");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int count_neighbors(int row, int col) {
    int count = 0;
    if (row > 0 && grid[row - 1][col] == 1) {
        count++;
    }
    if (col > 0 && grid[row][col - 1] == 1) {
        count++;
    }
    if (row < ROWS - 1 && grid[row + 1][col] == 1) {
        count++;
    }
    if (col < COLS - 1 && grid[row][col + 1] == 1) {
        count++;
    }
    return count;
}

void percolate(int row, int col) {
    if (row < 0 || row >= ROWS || col < 0 || col >= COLS) {
        return;
    }
    if (grid[row][col] == 1) {
        grid[row][col] = 2;
        drops++;
    } else if (grid[row][col] == 0 && count_neighbors(row, col) == 3) {
        grid[row][col] = 1;
    }
}

int main() {
    init();
    int row = 0, col = 0;
    while (drops < DROPS) {
        percolate(row, col);
        display();
        drops++;
        if (row == ROWS - 1) {
            row = 0;
        } else {
            row++;
        }
    }
    printf("Simulation complete!\n");
    return 0;
}