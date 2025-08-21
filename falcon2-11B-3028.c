//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

int main() {
    int grid[HEIGHT][WIDTH];

    srand(time(NULL));

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = rand() % 2? 1 : 0;
        }
    }

    printf("Initial grid:\n");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }

    for (int i = 0; i < 100; i++) {
        int next_gen[HEIGHT][WIDTH];
        int num_alive = 0;

        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                int live_neighbors = 0;

                if (i > 0) live_neighbors += grid[i - 1][j];
                if (i < HEIGHT - 1) live_neighbors += grid[i + 1][j];
                if (j > 0) live_neighbors += grid[i][j - 1];
                if (j < WIDTH - 1) live_neighbors += grid[i][j + 1];

                if (grid[i][j] == 1 && (live_neighbors < 2 || live_neighbors > 3)) {
                    next_gen[i][j] = 0;
                } else if (grid[i][j] == 0 && live_neighbors == 3) {
                    next_gen[i][j] = 1;
                } else {
                    next_gen[i][j] = grid[i][j];
                }
            }
        }

        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                grid[i][j] = next_gen[i][j];
            }
        }

        printf("\nGeneration %d:\n", i + 1);
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                printf("%d ", grid[i][j]);
            }
            printf("\n");
        }
    }

    return 0;
}