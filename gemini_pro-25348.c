//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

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
        // Display the game board
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                printf(board[i][j] ? "█" : " ");
            }
            printf("\n");
        }

        // Update the game board
        int newBoard[HEIGHT][WIDTH];
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                // Count the number of living neighbors
                int neighbors = 0;
                for (int k = -1; k <= 1; k++) {
                    for (int l = -1; l <= 1; l++) {
                        if (k == 0 && l == 0) {
                            continue;
                        }
                        if (i + k >= 0 && i + k < HEIGHT && j + l >= 0 && j + l < WIDTH) {
                            neighbors += board[i + k][j + l];
                        }
                    }
                }

                // Apply the game rules
                if (board[i][j]) {
                    if (neighbors < 2 || neighbors > 3) {
                        newBoard[i][j] = 0;
                    } else {
                        newBoard[i][j] = 1;
                    }
                } else {
                    if (neighbors == 3) {
                        newBoard[i][j] = 1;
                    } else {
                        newBoard[i][j] = 0;
                    }
                }
            }
        }

        // Copy the new board to the old board
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                board[i][j] = newBoard[i][j];
            }
        }

        // Sleep for a while
        usleep(100000);
    }

    return 0;
}