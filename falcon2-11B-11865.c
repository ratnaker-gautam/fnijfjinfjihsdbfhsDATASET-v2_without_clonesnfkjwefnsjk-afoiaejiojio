//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int board[100][100];
    for (int i = 0; i < 100; i++) {
        for (int j = 0; j < 100; j++) {
            board[i][j] = 0;
        }
    }

    // Generate random initial state
    for (int i = 0; i < 100; i++) {
        for (int j = 0; j < 100; j++) {
            int r = rand() % 2;
            if (r == 0) {
                board[i][j] = 1;
            }
        }
    }

    // Initialize percolation simulator
    int percolation_count = 0;
    int percolation_steps = 0;
    while (percolation_steps < 10000) {
        percolation_steps++;

        // Check neighboring cells
        for (int i = 0; i < 100; i++) {
            for (int j = 0; j < 100; j++) {
                if (board[i][j] == 1) {
                    int neighbors = 0;
                    for (int x = -1; x <= 1; x++) {
                        for (int y = -1; y <= 1; y++) {
                            if (x == 0 && y == 0) continue;
                            int neighbor_i = i + x;
                            int neighbor_j = j + y;
                            if (neighbor_i >= 0 && neighbor_i < 100 && neighbor_j >= 0 && neighbor_j < 100 && board[neighbor_i][neighbor_j] == 1) {
                                neighbors++;
                            }
                        }
                    }

                    // If cell has 4 or more neighbors, it percolates
                    if (neighbors >= 4) {
                        board[i][j] = 1;
                        percolation_count++;
                    }
                }
            }
        }
    }

    printf("Percolation count: %d\n", percolation_count);
    return 0;
}