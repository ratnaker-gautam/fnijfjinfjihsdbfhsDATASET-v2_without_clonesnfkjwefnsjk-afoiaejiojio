//Code Llama-13B DATASET v1.0 Category: Percolation Simulator ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define N 10
#define MAX_TRIES 10000

int main(void) {
    int tries = 0;
    int failed = 0;
    int passed = 0;
    int grid[N][N];

    srand(time(NULL));

    while (tries < MAX_TRIES) {
        tries++;
        memset(grid, 0, sizeof(grid));

        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                grid[i][j] = rand() % 2;
            }
        }

        int row, col;
        while (1) {
            row = rand() % N;
            col = rand() % N;
            if (grid[row][col] == 0) {
                break;
            }
        }

        grid[row][col] = 1;

        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                if (grid[i][j] == 1 && (i == 0 || grid[i - 1][j] == 1) && (j == 0 || grid[i][j - 1] == 1)) {
                    failed++;
                    break;
                }
            }
        }

        if (failed == 0) {
            passed++;
        }

        printf("Tries: %d, Passed: %d, Failed: %d\n", tries, passed, failed);
    }

    printf("Passed: %d, Failed: %d\n", passed, failed);

    return 0;
}