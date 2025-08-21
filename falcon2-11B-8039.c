//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: systematic
#include <stdio.h>
#include <stdlib.h>

// Function to print the current state of the board
void printBoard(int board[8][8]) {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

// Function to update the board for the next generation
void updateBoard(int board[8][8]) {
    int count_alive = 0;
    int new_board[8][8];

    // Iterate through the board
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            // Count the number of live neighbors
            int live_neighbors = 0;

            // Check the top row
            if (i > 0) {
                if (board[i - 1][j]) live_neighbors++;
            }
            // Check the bottom row
            if (i < 7) {
                if (board[i + 1][j]) live_neighbors++;
            }
            // Check the left column
            if (j > 0) {
                if (board[i][j - 1]) live_neighbors++;
            }
            // Check the right column
            if (j < 7) {
                if (board[i][j + 1]) live_neighbors++;
            }

            // If the current cell is alive and has 2 or 3 live neighbors, it survives
            if (board[i][j] && (live_neighbors == 2 || live_neighbors == 3)) {
                count_alive++;
            }

            // If the current cell is dead and has exactly 3 live neighbors, it becomes alive
            if (!board[i][j] && live_neighbors == 3) {
                count_alive++;
            }

            // If the current cell is dead and has < 2 or > 3 live neighbors, it dies
            if (!board[i][j] && live_neighbors < 2 || live_neighbors > 3) {
                count_alive--;
            }

            // Copy the updated state to the new board
            new_board[i][j] = (count_alive > 0)? 1 : 0;
        }
    }

    // Copy the new board to the original board
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            board[i][j] = new_board[i][j];
        }
    }
}

// Main function
int main() {
    int board[8][8];

    // Initialize the board
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            board[i][j] = rand() % 2;
        }
    }

    // Print the initial state
    printf("Initial state:\n");
    printBoard(board);
    printf("\n");

    // Play the game for a few generations
    for (int i = 0; i < 10; i++) {
        // Update the board for the next generation
        updateBoard(board);

        // Print the current state
        printf("Generation %d:\n", i + 1);
        printBoard(board);
        printf("\n");
    }

    return 0;
}