//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10

#define ALIVE 1
#define DEAD 0

int grid[HEIGHT][WIDTH];

void printGrid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

void updateGrid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int aliveNeighbors = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if (k == 0 && l == 0) continue;
                    if (i + k >= 0 && i + k < HEIGHT && j + l >= 0 && j + l < WIDTH) {
                        aliveNeighbors += grid[i + k][j + l];
                    }
                }
            }
            if (grid[i][j] == ALIVE) {
                if (aliveNeighbors < 2) {
                    grid[i][j] = DEAD;
                } else if (aliveNeighbors > 3) {
                    grid[i][j] = DEAD;
                }
            } else {
                if (aliveNeighbors == 3) {
                    grid[i][j] = ALIVE;
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = rand() % 2;
        }
    }
    for (int i = 0; i < 100; i++) {
        printGrid();
        updateGrid();
    }
    return 0;
}