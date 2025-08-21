//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_X 100
#define MAX_Y 100

int main(int argc, char **argv) {
    int x, y, i, j, num_squares = 10000;
    int grid[MAX_X][MAX_Y];
    srand(time(NULL));

    for (i = 0; i < MAX_X; i++) {
        for (j = 0; j < MAX_Y; j++) {
            grid[i][j] = 0;
        }
    }

    for (i = 0; i < num_squares; i++) {
        x = rand() % MAX_X;
        y = rand() % MAX_Y;

        if (grid[x][y] == 0) {
            grid[x][y] = 1;

            for (j = 0; j < MAX_X; j++) {
                if (grid[j][y] == 0) {
                    grid[j][y] = 1;
                }
            }

            for (j = 0; j < MAX_Y; j++) {
                if (grid[x][j] == 0) {
                    grid[x][j] = 1;
                }
            }
        }
    }

    int connected = 0;

    for (i = 0; i < MAX_X; i++) {
        for (j = 0; j < MAX_Y; j++) {
            if (grid[i][j] == 1) {
                connected = 1;
                break;
            }
        }

        if (connected == 1) {
            break;
        }
    }

    if (connected == 1) {
        printf("Percolation detected!\n");
    } else {
        printf("No percolation detected.\n");
    }

    return 0;
}