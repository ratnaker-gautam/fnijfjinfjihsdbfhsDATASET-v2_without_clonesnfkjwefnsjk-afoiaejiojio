//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int board[100][100];
    int i, j, k;

    // Initialize board
    for (i = 0; i < 100; i++) {
        for (j = 0; j < 100; j++) {
            board[i][j] = 0;
        }
    }

    // Set random number seed
    srand(time(NULL));

    // Set all nodes to 1
    for (i = 0; i < 100; i++) {
        for (j = 0; j < 100; j++) {
            board[i][j] = 1;
        }
    }

    // Simulate percolation
    for (k = 0; k < 100; k++) {
        for (i = 0; i < 100; i++) {
            for (j = 0; j < 100; j++) {
                if (board[i][j] == 1 && (i > 0 && board[i-1][j] == 1) && (j > 0 && board[i][j-1] == 1)) {
                    board[i][j] = 2; // Percolation
                } else {
                    board[i][j] = 0; // No percolation
                }
            }
        }
    }

    // Print board
    printf("Board:\n");
    for (i = 0; i < 100; i++) {
        for (j = 0; j < 100; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    // Print results
    printf("Percolation:\n");
    for (i = 0; i < 100; i++) {
        for (j = 0; j < 100; j++) {
            if (board[i][j] == 2) {
                printf("Percolated at (%d, %d)\n", i, j);
            }
        }
    }

    return 0;
}