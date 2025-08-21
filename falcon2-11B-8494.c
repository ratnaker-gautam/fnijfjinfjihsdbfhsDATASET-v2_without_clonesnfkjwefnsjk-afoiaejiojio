//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    // Create an array to represent the game board
    int board[100][100];
    int i, j;

    // Initialize the board with random values
    for (i = 0; i < 100; i++) {
        for (j = 0; j < 100; j++) {
            board[i][j] = rand() % 2;
        }
    }

    // Set up the rules of the game
    int nextBoard[100][100];
    int neighbours = 0;

    for (i = 0; i < 100; i++) {
        for (j = 0; j < 100; j++) {
            // Count the number of live neighbours for each cell
            neighbours = 0;
            if (i > 0 && board[i-1][j] == 1) {
                neighbours++;
            }
            if (j > 0 && board[i][j-1] == 1) {
                neighbours++;
            }
            if (i < 99 && board[i+1][j] == 1) {
                neighbours++;
            }
            if (j < 99 && board[i][j+1] == 1) {
                neighbours++;
            }

            // Apply the rules of the game
            if (board[i][j] == 1 && (neighbours < 2 || neighbours > 3)) {
                nextBoard[i][j] = 0;
            } else if (board[i][j] == 0 && neighbours == 3) {
                nextBoard[i][j] = 1;
            } else {
                nextBoard[i][j] = board[i][j];
            }
        }
    }

    // Update the board with the next generation
    for (i = 0; i < 100; i++) {
        for (j = 0; j < 100; j++) {
            board[i][j] = nextBoard[i][j];
        }
    }

    // Print the current state of the board
    for (i = 0; i < 100; i++) {
        for (j = 0; j < 100; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    return 0;
}