//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30
#define DROPS 5000

int grid[ROWS][COLS];
int num_drops;

void init_grid() {
    srand(time(NULL));
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = rand() % 2;
        }
    }
    num_drops = 0;
}

void percolate() {
    int x, y;
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (grid[i][j] == 1) {
                x = i - 1;
                y = j;
                while (x >= 0 && grid[x][y] == 1) {
                    grid[x][y] = 0;
                    x--;
                }
                x = i + 1;
                y = j;
                while (x < ROWS && grid[x][y] == 1) {
                    grid[x][y] = 0;
                    x++;
                }
                y = j - 1;
                while (y >= 0 && grid[i][y] == 1) {
                    grid[i][y] = 0;
                    y--;
                }
                y = j + 1;
                while (y < COLS && grid[i][y] == 1) {
                    grid[i][y] = 0;
                    y++;
                }
            }
        }
    }
}

void drop() {
    int x, y;
    do {
        x = rand() % ROWS;
        y = rand() % COLS;
    } while (grid[x][y]!= 1);
    grid[x][y] = 2;
    num_drops++;
}

int main() {
    init_grid();
    for (int i = 0; i < DROPS; i++) {
        drop();
        percolate();
        printf("Dropped %d drops\n", num_drops);
    }
    return 0;
}