//Gemma-7B DATASET v1.0 Category: Weather simulation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {

    int i, j, x, y;
    int grid[20][20] = {{0}};
    int temp[20][20] = {{0}};

    time_t t = time(NULL);

    for (i = 0; i < 20; i++) {
        for (j = 0; j < 20; j++) {
            grid[i][j] = rand() % 10;
            temp[i][j] = grid[i][j];
        }
    }

    for (x = 0; x < 20; x++) {
        for (y = 0; y < 20; y++) {
            int neighbors = 0;
            for (i = -1; i <= 1; i++) {
                for (j = -1; j <= 1; j++) {
                    if (grid[x + i][y + j] != 0) {
                        neighbors++;
                    }
                }
            }
            temp[x][y] = grid[x][y] + neighbors - 1;
        }
    }

    for (i = 0; i < 20; i++) {
        for (j = 0; j < 20; j++) {
            grid[i][j] = temp[i][j];
        }
    }

    for (i = 0; i < 20; i++) {
        for (j = 0; j < 20; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }

    printf("Time taken: %.2f seconds", time(NULL) - t);

    return 0;
}