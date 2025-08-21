//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int board[1000][1000]; // Create a 1000x1000 array to represent the board
    for (int i = 0; i < 1000; i++) {
        for (int j = 0; j < 1000; j++) {
            board[i][j] = 0; // Initialize all cells to be empty
        }
    }

    // Set up the initial configuration of the board
    int open[1000][1000];
    for (int i = 0; i < 1000; i++) {
        for (int j = 0; j < 1000; j++) {
            open[i][j] = 1; // Set all cells to be open at the beginning
        }
    }

    srand(time(NULL)); // Seed the random number generator
    int n = 10; // Number of random points to generate
    for (int i = 0; i < n; i++) {
        int x = rand() % 1000;
        int y = rand() % 1000;
        int r = rand() % 2; // Generate a random number between 0 and 1
        if (r == 0) {
            open[x][y] = 0; // Set the randomly generated point as closed
        } else {
            open[x][y] = 1; // Set the randomly generated point as open
        }
    }

    // Perform the percolation simulation
    int counter = 0;
    int iterations = 100;
    for (int i = 0; i < iterations; i++) {
        int k = 0;
        for (int x = 0; x < 1000; x++) {
            for (int y = 0; y < 1000; y++) {
                if (board[x][y] == 0) {
                    continue;
                }
                int neighbors = 0;
                if (x > 0 && board[x - 1][y] == 0) {
                    neighbors++;
                }
                if (y > 0 && board[x][y - 1] == 0) {
                    neighbors++;
                }
                if (x < 999 && board[x + 1][y] == 0) {
                    neighbors++;
                }
                if (y < 999 && board[x][y + 1] == 0) {
                    neighbors++;
                }
                if (neighbors >= 4) {
                    board[x][y] = 1;
                    k++;
                }
            }
        }
        counter += k;
    }

    printf("After %d iterations, %d cells are connected.\n", iterations, counter);

    return 0;
}