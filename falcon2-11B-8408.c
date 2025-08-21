//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int board[100][100];
    int i, j, k;
    int aliveCells = 0;

    // Initialize the board with random live cells
    for (i = 0; i < 100; i++) {
        for (j = 0; j < 100; j++) {
            board[i][j] = rand() % 2;
            if (board[i][j] == 1) {
                aliveCells++;
            }
        }
    }

    printf("Initial board:\n");
    for (i = 0; i < 100; i++) {
        for (j = 0; j < 100; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    // Iterate through the generations
    for (k = 0; k < 100; k++) {
        // Create a copy of the current board
        int newBoard[100][100];
        for (i = 0; i < 100; i++) {
            for (j = 0; j < 100; j++) {
                newBoard[i][j] = board[i][j];
            }
        }

        // Update the board based on the rules of Conway's Game of Life
        for (i = 0; i < 100; i++) {
            for (j = 0; j < 100; j++) {
                int liveNeighbors = 0;

                // Check the live neighbors in the 3x3 grid
                if (i > 0 && j > 0 && i < 100 && j < 100 && board[i-1][j-1] == 1) {
                    liveNeighbors++;
                }

                if (i > 0 && j > 0 && i < 100 && j < 100 && board[i-1][j] == 1) {
                    liveNeighbors++;
                }

                if (i > 0 && j < 100 && i < 100 && board[i-1][j+1] == 1) {
                    liveNeighbors++;
                }

                if (i > 0 && j < 100 && i < 100 && board[i][j-1] == 1) {
                    liveNeighbors++;
                }

                if (i > 0 && j == 0 && i < 100 && board[i-1][j+1] == 1) {
                    liveNeighbors++;
                }

                if (i > 0 && j == 0 && i < 100 && board[i-1][j] == 1) {
                    liveNeighbors++;
                }

                if (i > 0 && j == 99 && i < 100 && board[i-1][j-1] == 1) {
                    liveNeighbors++;
                }

                if (i > 0 && j == 99 && i < 100 && board[i-1][j] == 1) {
                    liveNeighbors++;
                }

                if (i < 100 && j > 0 && i < 100 && board[i+1][j-1] == 1) {
                    liveNeighbors++;
                }

                if (i < 100 && j > 0 && i < 100 && board[i][j-1] == 1) {
                    liveNeighbors++;
                }

                if (i < 100 && j < 100 && i < 100 && board[i+1][j+1] == 1) {
                    liveNeighbors++;
                }

                if (i < 100 && j < 100 && i < 100 && board[i][j+1] == 1) {
                    liveNeighbors++;
                }

                if (i < 100 && j == 0 && i < 100 && board[i+1][j+1] == 1) {
                    liveNeighbors++;
                }

                if (i < 100 && j == 0 && i < 100 && board[i][j+1] == 1) {
                    liveNeighbors++;
                }

                if (i < 100 && j == 99 && i < 100 && board[i+1][j-1] == 1) {
                    liveNeighbors++;
                }

                if (i < 100 && j == 99 && i < 100 && board[i][j-1] == 1) {
                    liveNeighbors++;
                }

                // Update the new board based on the live neighbors
                if (board[i][j] == 1 && (liveNeighbors == 2 || liveNeighbors == 3)) {
                    newBoard[i][j] = 1;
                } else if (board[i][j] == 1 && liveNeighbors < 2) {
                    newBoard[i][j] = 0;
                } else if (board[i][j] == 0 && liveNeighbors == 3) {
                    newBoard[i][j] = 1;
                }
            }
        }

        // Swap the old board with the new board
        for (i = 0; i < 100; i++) {
            for (j = 0; j < 100; j++) {
                board[i][j] = newBoard[i][j];
            }
        }

        // Print the updated board
        printf("Generation %d:\n", k+1);
        for (i = 0; i < 100; i++) {
            for (j = 0; j < 100; j++) {
                printf("%d ", board[i][j]);
            }
            printf("\n");
        }
    }

    return 0;
}