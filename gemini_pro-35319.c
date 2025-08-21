//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 24
#define COLS 80
#define GEN  100

int main() {
    srand(time(NULL));
    int grid[ROWS][COLS], next[ROWS][COLS];

    // Initialize grid
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = rand() % 2;
        }
    }

    // Game loop
    for (int gen = 0; gen < GEN; gen++) {
        printf("Generation %d:\n", gen);

        // Calculate next generation
        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                int count = 0;

                // Count neighbors
                for (int r = -1; r <= 1; r++) {
                    for (int c = -1; c <= 1; c++) {
                        if (r == 0 && c == 0) continue;
                        if (i + r < 0 || i + r >= ROWS || j + c < 0 || j + c >= COLS) {
                            // Use toroidal boundaries
                            count += grid[(i + r + ROWS) % ROWS][(j + c + COLS) % COLS];
                        } else {
                            count += grid[i + r][j + c];
                        }
                    }
                }

                // Apply rules
                if (grid[i][j] == 1) {
                    next[i][j] = count == 2 || count == 3;
                } else {
                    next[i][j] = count == 3;
                }
            }
        }

        // Display grid
        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                printf("%c", next[i][j] ? '@' : '.');
            }
            printf("\n");
        }

        // Update grid
        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                grid[i][j] = next[i][j];
            }
        }
    }

    return 0;
}