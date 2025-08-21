//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: Ken Thompson
#include <stdio.h>

#define MAX_SIZE 10

int main() {
    int board[MAX_SIZE][MAX_SIZE];
    int i, j, k, l, generation = 0;

    // Initialize the board
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            board[i][j] = 0;
        }
    }

    // Create a random board
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            board[i][j] = rand() % 2;
        }
    }

    // Simulate life
    while (generation < 10) {
        for (k = 0; k < MAX_SIZE; k++) {
            for (l = 0; l < MAX_SIZE; l++) {
                int neighbors = 0;
                // Count the number of neighbors
                for (i = -1; i <= 1; i++) {
                    for (j = -1; j <= 1; j++) {
                        if (board[k + i][l + j] == 1) {
                            neighbors++;
                        }
                    }
                }
                // Apply the Game of Life rules
                if (board[k][l] == 1 && neighbors < 2) {
                    board[k][l] = 0;
                } else if (board[k][l] == 0 && neighbors == 3) {
                    board[k][l] = 1;
                }
            }
        }
        generation++;
    }

    // Print the final board
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    return 0;
}