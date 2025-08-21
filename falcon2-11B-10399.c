//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    // Initialize the game board with random initial states
    int board[10][10] = {
        {0, 1, 0, 0, 0, 1, 0, 0, 0, 0},
        {0, 1, 0, 1, 0, 1, 0, 0, 0, 0},
        {0, 1, 0, 1, 0, 0, 0, 0, 0, 0},
        {0, 1, 0, 1, 0, 1, 0, 0, 0, 0},
        {0, 1, 0, 1, 0, 0, 0, 0, 0, 0},
        {0, 1, 0, 1, 0, 1, 0, 0, 0, 0},
        {0, 1, 0, 1, 0, 0, 0, 0, 0, 0},
        {0, 1, 0, 1, 0, 1, 0, 0, 0, 0},
        {0, 1, 0, 1, 0, 0, 0, 0, 0, 0},
        {0, 1, 0, 1, 0, 1, 0, 0, 0, 0}
    };

    // Function to simulate one generation of the game
    void simulate_generation(int board[10][10]) {
        // Iterate over each cell in the board
        for (int i = 0; i < 10; i++) {
            for (int j = 0; j < 10; j++) {
                // Count the number of live neighbors for the current cell
                int live_neighbors = 0;
                
                // Check the neighbors in the 3x3 grid around the current cell
                if (i > 0 && j > 0) {
                    live_neighbors += board[i - 1][j - 1];
                    live_neighbors += board[i - 1][j];
                    live_neighbors += board[i - 1][j + 1];
                    live_neighbors += board[i][j - 1];
                    live_neighbors += board[i][j + 1];
                    live_neighbors += board[i + 1][j - 1];
                    live_neighbors += board[i + 1][j];
                    live_neighbors += board[i + 1][j + 1];
                }
                
                // Determine the next state of the current cell
                if (board[i][j] == 0 && live_neighbors == 3) {
                    board[i][j] = 1;
                } else if (board[i][j] == 1 && (live_neighbors < 2 || live_neighbors > 3)) {
                    board[i][j] = 0;
                }
            }
        }
    }

    // Simulate multiple generations of the game
    for (int i = 0; i < 50; i++) {
        simulate_generation(board);
    }

    // Print the final state of the game board
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    return 0;
}