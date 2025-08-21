//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define CELL_SIZE 10
#define ROWS 10
#define COLS 10

int main() {
    srand(time(NULL));
    int cells[ROWS][COLS];

    // Initialize the grid with random live cells
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            cells[i][j] = 1;
        }
    }

    printf("Initial grid:\n");
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", cells[i][j]);
        }
        printf("\n");
    }

    for (int iteration = 0; iteration < 100; iteration++) {
        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                // Update cell based on Game of Life rules
                int liveNeighbors = 0;
                for (int x = -1; x <= 1; x++) {
                    for (int y = -1; y <= 1; y++) {
                        if (x == 0 && y == 0) {
                            continue;
                        }
                        int row = i + x;
                        int col = j + y;
                        if (row >= 0 && row < ROWS && col >= 0 && col < COLS) {
                            liveNeighbors += cells[row][col];
                        }
                    }
                }

                if (cells[i][j] == 1 && liveNeighbors < 2 || liveNeighbors > 3) {
                    cells[i][j] = 0;
                } else if (cells[i][j] == 0 && liveNeighbors == 3) {
                    cells[i][j] = 1;
                }
            }
        }

        printf("Iteration %d:\n", iteration + 1);
        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                printf("%d ", cells[i][j]);
            }
            printf("\n");
        }
    }

    return 0;
}