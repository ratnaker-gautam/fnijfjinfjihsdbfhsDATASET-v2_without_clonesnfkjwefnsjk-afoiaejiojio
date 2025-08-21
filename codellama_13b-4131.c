//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: irregular
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 32
#define HEIGHT 32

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
            int liveNeighbors = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if (k == 0 && l == 0) continue;
                    int row = (i + k + HEIGHT) % HEIGHT;
                    int col = (j + l + WIDTH) % WIDTH;
                    liveNeighbors += grid[row][col];
                }
            }
            if (liveNeighbors < 2 || liveNeighbors > 3) {
                grid[i][j] = 0;
            } else if (liveNeighbors == 3) {
                grid[i][j] = 1;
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
    printGrid();
    for (int i = 0; i < 100; i++) {
        updateGrid();
        printGrid();
    }
    return 0;
}