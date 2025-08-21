//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 30
#define DROPS 500

int main() {
    int grid[HEIGHT][WIDTH];
    int i, j, k, count = 0;
    int top = 0, bottom = HEIGHT - 1;

    srand(time(NULL));

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            grid[i][j] = rand() % 2;
        }
    }

    for (k = 0; k < DROPS; k++) {
        i = rand() % HEIGHT;
        j = rand() % WIDTH;

        if (grid[i][j] == 0) {
            grid[i][j] = 1;
            count++;

            if (i > 0 && grid[i - 1][j] == 1) {
                grid[i - 1][j] = 0;
            }

            if (i < HEIGHT - 1 && grid[i + 1][j] == 1) {
                grid[i + 1][j] = 0;
            }

            if (j > 0 && grid[i][j - 1] == 1) {
                grid[i][j - 1] = 0;
            }

            if (j < WIDTH - 1 && grid[i][j + 1] == 1) {
                grid[i][j + 1] = 0;
            }
        }
    }

    printf("Total drops: %d\n", DROPS);
    printf("Total percolated drops: %d\n", count);

    return 0;
}