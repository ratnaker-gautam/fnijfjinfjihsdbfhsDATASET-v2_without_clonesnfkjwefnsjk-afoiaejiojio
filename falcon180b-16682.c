//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 1000
#define THRESHOLD 3

int grid[ROWS][COLS];
int numDrops;

void init() {
    srand(time(NULL));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = -1;
        }
    }
    numDrops = 0;
}

void percolate() {
    int x, y, k;
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] > 0 && grid[i][j] < THRESHOLD) {
                // Check if this cell needs to percolate
                x = i - 1;
                y = j - 1;
                while (x >= 0 && y >= 0 && grid[x][y] < THRESHOLD) {
                    grid[x][y] += 1;
                    x--;
                    y--;
                }
                x = i + 1;
                y = j + 1;
                while (x < ROWS && y < COLS && grid[x][y] < THRESHOLD) {
                    grid[x][y] += 1;
                    x++;
                    y++;
                }
            }
        }
    }
}

void display() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == -1) {
                printf(" ");
            } else {
                printf("%d", grid[i][j]);
            }
        }
        printf("\n");
    }
}

int main() {
    init();
    for (int i = 0; i < DROPS; i++) {
        int x, y;
        do {
            x = rand() % ROWS;
            y = rand() % COLS;
        } while (grid[x][y]!= -1);
        grid[x][y] = i + 1;
        numDrops++;
    }
    percolate();
    printf("Drops: %d\n", numDrops);
    display();
    return 0;
}