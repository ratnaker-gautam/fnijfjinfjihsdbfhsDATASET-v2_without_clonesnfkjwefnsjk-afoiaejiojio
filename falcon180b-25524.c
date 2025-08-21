//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 30
#define P 0.5
#define N_STEPS 1000

int main() {
    int i, j;
    int **grid;
    int top[HEIGHT];
    int bottom[HEIGHT];
    int left[WIDTH];
    int right[WIDTH];
    int count = 0;
    int total = 0;
    int choice;
    srand(time(0));

    // Initialize the grid with top and bottom boundaries
    for (i = 0; i < HEIGHT; i++) {
        top[i] = -1;
        bottom[i] = -1;
    }

    // Initialize the grid with left and right boundaries
    for (j = 0; j < WIDTH; j++) {
        left[j] = -1;
        right[j] = -1;
    }

    grid = (int **)malloc(HEIGHT * sizeof(int *));
    for (i = 0; i < HEIGHT; i++) {
        grid[i] = (int *)malloc(WIDTH * sizeof(int));
        for (j = 0; j < WIDTH; j++) {
            grid[i][j] = 0;
        }
    }

    // Initialize the grid with random blocks
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (rand() % 2 == 0) {
                grid[i][j] = 1;
                count++;
            }
        }
    }

    printf("Initial grid:\n");
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }

    while (count > 0) {
        for (i = 0; i < HEIGHT; i++) {
            for (j = 0; j < WIDTH; j++) {
                if (grid[i][j] == 1) {
                    if (top[i] == -1) {
                        top[i] = i;
                    }
                    if (bottom[i] == -1) {
                        bottom[i] = i;
                    }
                    if (left[j] == -1) {
                        left[j] = j;
                    }
                    if (right[j] == -1) {
                        right[j] = j;
                    }
                }
            }
        }

        for (i = 0; i < HEIGHT; i++) {
            for (j = 0; j < WIDTH; j++) {
                if (grid[i][j] == 1) {
                    if (top[i] == -1 || bottom[i] == -1 || left[j] == -1 || right[j] == -1) {
                        grid[i][j] = 0;
                        count--;
                        total++;
                    } else if (rand() % 2 == 0) {
                        grid[i][j] = 0;
                        count--;
                        total++;
                    }
                }
            }
        }
    }

    printf("Final grid:\n");
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }

    printf("Total number of blocks: %d\n", total);

    return 0;
}