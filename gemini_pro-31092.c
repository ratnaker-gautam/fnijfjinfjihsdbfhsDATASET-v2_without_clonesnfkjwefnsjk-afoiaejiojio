//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 100

typedef struct {
    int x;
    int y;
} point;

int main() {
    // Initialize the game board
    int board[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = rand() % 2;
        }
    }

    // Main game loop
    while (1) {
        // Print the game board
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                printf("%d", board[i][j]);
            }
            printf("\n");
        }

        // Update the game board
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                // Count the number of neighbors
                int neighbors = 0;
                for (int dx = -1; dx <= 1; dx++) {
                    for (int dy = -1; dy <= 1; dy++) {
                        if (dx == 0 && dy == 0) {
                            continue;
                        }
                        int x = (i + dx + HEIGHT) % HEIGHT;
                        int y = (j + dy + WIDTH) % WIDTH;
                        neighbors += board[x][y];
                    }
                }

                // Update the cell
                if (board[i][j] == 1) {
                    if (neighbors < 2 || neighbors > 3) {
                        board[i][j] = 0;
                    }
                } else {
                    if (neighbors == 3) {
                        board[i][j] = 1;
                    }
                }
            }
        }

        // Sleep for a bit
        usleep(100000);
    }

    return 0;
}