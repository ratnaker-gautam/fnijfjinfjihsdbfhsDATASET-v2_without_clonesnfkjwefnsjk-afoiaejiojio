//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(0)); // Seed the random number generator

    // Initialize the board
    int board[10][10];
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            board[i][j] = 0; // Initialize all cells as closed
        }
    }

    // Define the starting cell
    int startX = rand() % 10;
    int startY = rand() % 10;

    // Start the simulation
    int count = 0;
    while (count < 100) {
        int x = rand() % 10;
        int y = rand() % 10;

        // Check if the cell is open or closed
        if (board[x][y] == 0) {
            // Check if the cell is adjacent to an open cell
            int numAdjOpen = 0;
            for (int i = -1; i <= 1; i++) {
                for (int j = -1; j <= 1; j++) {
                    if (i == 0 && j == 0) {
                        continue;
                    }
                    int adjX = x + i;
                    int adjY = y + j;
                    if (adjX >= 0 && adjX < 10 && adjY >= 0 && adjY < 10 && board[adjX][adjY] == 1) {
                        numAdjOpen++;
                    }
                }
            }

            // Open the cell if it has enough adjacent open cells
            if (numAdjOpen >= 2) {
                board[x][y] = 1;
                count++;
                if (startX == x && startY == y) {
                    // Print the current state of the board
                    printf("Board state after %d iterations:\n", count);
                    for (int i = 0; i < 10; i++) {
                        for (int j = 0; j < 10; j++) {
                            printf("%d ", board[i][j]);
                        }
                        printf("\n");
                    }
                    printf("\n");
                }
            }
        }
    }

    // Print the final state of the board
    printf("Final board state:\n");
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    return 0;
}