//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 10
#define WIDTH 10
#define DROPS 100

int main() {
    int grid[HEIGHT][WIDTH];
    int i, j, k;
    int count = 0;
    int top = 0;
    int bottom = HEIGHT - 1;
    int left = 0;
    int right = WIDTH - 1;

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
        } else {
            grid[i][j] = 0;
        }

        if (i == top) {
            top--;
        }

        if (i == bottom) {
            bottom++;
        }

        if (j == left) {
            left++;
        }

        if (j == right) {
            right--;
        }
    }

    printf("Grid after %d drops:\n", DROPS);

    for (i = top; i <= bottom; i++) {
        for (j = left; j <= right; j++) {
            if (grid[i][j] == 1) {
                printf("X");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }

    return 0;
}