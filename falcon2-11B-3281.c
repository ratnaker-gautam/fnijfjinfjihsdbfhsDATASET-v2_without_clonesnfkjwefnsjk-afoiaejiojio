//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(int argc, char *argv[]) {
    // Initialize random number generator
    srand(time(NULL));

    // Create a 2D array to represent the Game of Life
    int grid[10][10] = {0};

    // Set the initial state of the grid
    grid[0][0] = 1;
    grid[1][1] = 1;
    grid[2][2] = 1;
    grid[3][3] = 1;
    grid[4][4] = 1;
    grid[5][5] = 1;
    grid[6][6] = 1;
    grid[7][7] = 1;
    grid[8][8] = 1;
    grid[9][9] = 1;

    // Print the initial state of the grid
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }

    // Simulate the Game of Life for 20 iterations
    for (int i = 0; i < 20; i++) {
        // Create a copy of the current state of the grid
        int copy[10][10] = {0};
        for (int j = 0; j < 10; j++) {
            for (int k = 0; k < 10; k++) {
                copy[j][k] = grid[j][k];
            }
        }

        // Update the state of the grid based on the rules of the Game of Life
        for (int j = 0; j < 10; j++) {
            for (int k = 0; k < 10; k++) {
                int liveNeighbors = 0;
                int x = j;
                int y = k;
                while (x >= 0 && x < 10 && y >= 0 && y < 10) {
                    if (copy[x][y] == 1) {
                        liveNeighbors++;
                    }
                    y++;
                    x = (x + 1) % 10;
                }
                if (grid[j][k] == 1) {
                    if (liveNeighbors < 2 || liveNeighbors > 3) {
                        grid[j][k] = 0;
                    }
                } else if (liveNeighbors == 3) {
                    grid[j][k] = 1;
                }
            }
        }

        // Print the updated state of the grid
        for (int i = 0; i < 10; i++) {
            for (int j = 0; j < 10; j++) {
                printf("%d ", grid[i][j]);
            }
            printf("\n");
        }
    }

    return 0;
}