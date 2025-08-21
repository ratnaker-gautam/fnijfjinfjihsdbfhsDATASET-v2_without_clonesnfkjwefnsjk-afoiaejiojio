//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(int argc, char *argv[]) {
    int board[10][10];
    srand(time(NULL));
    int i, j;
    int activeCells = 0;
    int percolates = 0;

    // Initialize the board
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 10; j++) {
            board[i][j] = 0;
        }
    }

    // Simulate the percolation process
    for (int step = 0; step < 100; step++) {
        activeCells = 0;

        // Activate cells that have at least one active neighbor
        for (i = 0; i < 10; i++) {
            for (j = 0; j < 10; j++) {
                if (board[i][j] == 0) {
                    continue;
                }
                int count = 0;
                for (int k = -1; k <= 1; k++) {
                    for (int l = -1; l <= 1; l++) {
                        if (k!= 0 || l!= 0) {
                            if (i + k >= 0 && i + k < 10 &&
                                j + l >= 0 && j + l < 10) {
                                if (board[i + k][j + l] == 1) {
                                    count++;
                                }
                            }
                        }
                    }
                }
                if (count >= 4) {
                    board[i][j] = 1;
                    activeCells++;
                }
            }
        }

        // If the entire board is active, percolation has occurred
        if (activeCells == 100) {
            percolates++;
        }
    }

    // Print the final state of the board
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 10; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    // Print the number of percolation events
    printf("Number of percolation events: %d\n", percolates);

    return 0;
}