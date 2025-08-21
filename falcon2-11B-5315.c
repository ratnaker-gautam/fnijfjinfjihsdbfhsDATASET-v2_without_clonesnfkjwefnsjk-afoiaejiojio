//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: satisfied
#include <omp.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define N 100
#define M 100
#define ALIVE 1
#define DEAD 0
int main(void) {
    int grid[N][M] = {0};
    int i, j;
    srand(time(NULL));
    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            grid[i][j] = (rand() % 2)? ALIVE : DEAD;
        }
    }
    for (int gen = 0; gen < 10; gen++) {
        printf("Generation %d:\n", gen + 1);
        int next_grid[N][M] = {0};
        int num_live_neighbors[N][M];
        for (i = 0; i < N; i++) {
            for (j = 0; j < M; j++) {
                int live_neighbors = 0;
                for (int k = -1; k < 2; k++) {
                    for (int l = -1; l < 2; l++) {
                        if (i + k >= 0 && j + l >= 0 && i + k < N && j + l < M) {
                            if (grid[i + k][j + l]) {
                                live_neighbors++;
                            }
                        }
                    }
                }
                if (grid[i][j] == ALIVE) {
                    if (live_neighbors < 2 || live_neighbors > 3) {
                        next_grid[i][j] = DEAD;
                    } else {
                        next_grid[i][j] = ALIVE;
                    }
                } else {
                    if (live_neighbors == 3) {
                        next_grid[i][j] = ALIVE;
                    } else {
                        next_grid[i][j] = DEAD;
                    }
                }
                num_live_neighbors[i][j] = live_neighbors;
            }
        }
        for (i = 0; i < N; i++) {
            for (j = 0; j < M; j++) {
                grid[i][j] = next_grid[i][j];
            }
        }
    }
    return 0;
}