//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define ROWS 10
#define COLS 10
#define CONNECTED(x, y) (x >= 0 && x < ROWS && y >= 0 && y < COLS && grid[x][y])
#define INIT_CELL(x, y) (x >= 0 && x < ROWS && y >= 0 && y < COLS &&!grid[x][y])
#define DISCONNECTED(x, y) (!CONNECTED(x, y) && INIT_CELL(x, y))
#define ADJACENT(x, y) (x >= 0 && x < ROWS && y >= 0 && y < COLS &&!DISCONNECTED(x, y))
#define PRINT_GRID() \
for (int i = 0; i < ROWS; i++) \
for (int j = 0; j < COLS; j++) \
printf("%d", grid[i][j])

#define RANDOM(max) (rand() % (max))

int main() {
    srand(time(0));
    int grid[ROWS][COLS];
    int i, j, num_connected;

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            grid[i][j] = 0;
        }
    }

    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (i == 0 || j == 0 || i == ROWS - 1 || j == COLS - 1) {
                grid[i][j] = 1;
            } else {
                grid[i][j] = RANDOM(4);
            }
        }
    }

    num_connected = 0;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (grid[i][j] == 1 &&!DISCONNECTED(i, j)) {
                num_connected++;
            }
        }
    }

    printf("Total number of connected cells: %d\n", num_connected);

    PRINT_GRID();
    return 0;
}