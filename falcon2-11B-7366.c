//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

int main() {
    // Define the size of the board
    int size = 10;

    // Initialize the board with random initial states
    int board[size][size];
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            board[i][j] = rand() % 2;
        }
    }

    // Print the initial board
    printf("Initial board:\n");
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    // Simulate the game of life
    int iterations = 20;
    for (int i = 0; i < iterations; i++) {
        // Create a copy of the board
        int newBoard[size][size];
        for (int i = 0; i < size; i++) {
            for (int j = 0; j < size; j++) {
                newBoard[i][j] = board[i][j];
            }
        }

        // Apply the rules of the game of life
        for (int i = 0; i < size; i++) {
            for (int j = 0; j < size; j++) {
                // Count the number of live neighbors
                int liveNeighbors = 0;
                for (int k = -1; k <= 1; k += 2) {
                    for (int l = -1; l <= 1; l += 2) {
                        if (i + k >= 0 && i + k < size &&
                            j + l >= 0 && j + l < size) {
                            liveNeighbors += board[i + k][j + l];
                        }
                    }
                }

                // Apply the rules
                if (board[i][j] == 1 && (liveNeighbors == 2 || liveNeighbors == 3)) {
                    newBoard[i][j] = 1;
                } else if (board[i][j] == 0 && liveNeighbors == 3) {
                    newBoard[i][j] = 1;
                } else {
                    newBoard[i][j] = 0;
                }
            }
        }

        // Update the board
        for (int i = 0; i < size; i++) {
            for (int j = 0; j < size; j++) {
                board[i][j] = newBoard[i][j];
            }
        }
    }

    // Print the final board
    printf("Final board:\n");
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    return 0;
}