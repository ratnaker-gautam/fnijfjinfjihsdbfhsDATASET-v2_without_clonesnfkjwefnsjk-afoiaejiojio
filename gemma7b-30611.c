//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 20

int main() {
    int board[MAX_SIZE][MAX_SIZE] = {{0}};
    int i, j, k, l;

    // Initialize the board
    for (i = 0; i < MAX_SIZE; i++) {
        for (j = 0; j < MAX_SIZE; j++) {
            board[i][j] = rand() % 2;
        }
    }

    // Play the game
    while (1) {
        // Print the board
        for (i = 0; i < MAX_SIZE; i++) {
            for (j = 0; j < MAX_SIZE; j++) {
                printf("%d ", board[i][j]);
            }
            printf("\n");
        }

        // Calculate the next generation
        for (k = 0; k < MAX_SIZE; k++) {
            for (l = 0; l < MAX_SIZE; l++) {
                int neighbors = 0;
                for (i = -1; i <= 1; i++) {
                    for (j = -1; j <= 1; j++) {
                        if (board[k + i][l + j] == 1) {
                            neighbors++;
                        }
                    }
                }

                if (board[k][l] == 1 && neighbors < 2) {
                    board[k][l] = 0;
                } else if (board[k][l] == 0 && neighbors == 3) {
                    board[k][l] = 1;
                }
            }
        }

        // Check if the game is over
        if (board[0][0] == 0 && board[MAX_SIZE - 1][MAX_SIZE - 1] == 0) {
            break;
        }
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