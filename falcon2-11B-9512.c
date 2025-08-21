//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 20
#define LIVE 1
#define DEAD 0

int main() {
    int grid[ROWS][COLS];
    srand(time(NULL));

    printf("Initial grid:\n");
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = (rand() % 2) == 0? LIVE : DEAD;
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }

    printf("\nIteration 1:\n");
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int liveNeighbors = 0;
            for (int x = -1; x <= 1; x++) {
                for (int y = -1; y <= 1; y++) {
                    if (x == 0 && y == 0) {
                        continue;
                    }
                    int neighborIndex = i + x + (j + y) * ROWS;
                    if (neighborIndex >= 0 && neighborIndex < ROWS * COLS && grid[neighborIndex] == LIVE) {
                        liveNeighbors++;
                    }
                }
            }
            grid[i][j] = (grid[i][j] == LIVE && liveNeighbors == 2 || liveNeighbors == 3)? LIVE : DEAD;
        }
    }

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }

    return 0;
}