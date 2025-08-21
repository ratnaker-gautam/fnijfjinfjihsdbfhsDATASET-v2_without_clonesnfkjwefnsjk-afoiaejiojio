//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int i, j, k, count = 0;
    int board[10][10];

    // Initialize the board with blocked cells
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 10; j++) {
            board[i][j] = -1;
        }
    }

    // Open the top cell
    board[0][0] = 1;

    // Percolate the water
    for (k = 0; k < 100; k++) {
        for (i = 0; i < 9; i++) {
            for (j = 0; j < 9; j++) {
                if (board[i][j] == 1) {
                    // Check if there is a blocked cell below
                    if (board[i + 1][j] == -1) {
                        board[i + 1][j] = 1;
                    } else if (board[i][j + 1] == -1) {
                        board[i][j + 1] = 1;
                    } else if (board[i + 1][j + 1] == -1) {
                        board[i + 1][j + 1] = 1;
                    } else if (board[i + 1][j - 1] == -1) {
                        board[i + 1][j - 1] = 1;
                    }
                }
            }
        }
        count++;
    }

    // Print the final board
    printf("Final board:\n");
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 10; j++) {
            if (board[i][j] == 1) {
                printf("X ");
            } else if (board[i][j] == -1) {
                printf("- ");
            } else {
                printf("%d ", board[i][j]);
            }
        }
        printf("\n");
    }

    printf("The water percolated through the board %d times.\n", count);

    return 0;
}