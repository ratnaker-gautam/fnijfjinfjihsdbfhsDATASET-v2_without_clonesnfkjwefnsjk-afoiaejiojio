//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: systematic
// Game of Life in C
//
// Written by: [Your Name]
// Date: [Date]
//

#include <stdio.h>
#include <stdlib.h>

#define MAX_ROWS 100
#define MAX_COLS 100
#define MAX_ITERATIONS 1000

// Function to print the current state of the game
void print_state(char board[MAX_ROWS][MAX_COLS]) {
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            printf("%c", board[i][j]);
        }
        printf("\n");
    }
}

// Function to update the game state based on the rules of the game
void update_state(char board[MAX_ROWS][MAX_COLS]) {
    char new_board[MAX_ROWS][MAX_COLS];

    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            int neighbors = 0;

            // Count the number of living neighbors
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if (i + k >= 0 && i + k < MAX_ROWS && j + l >= 0 && j + l < MAX_COLS) {
                        if (board[i + k][j + l] == 'X') {
                            neighbors++;
                        }
                    }
                }
            }

            // Apply the rules of the game
            if (board[i][j] == 'X') {
                if (neighbors < 2 || neighbors > 3) {
                    new_board[i][j] = '_';
                } else {
                    new_board[i][j] = 'X';
                }
            } else {
                if (neighbors == 3) {
                    new_board[i][j] = 'X';
                } else {
                    new_board[i][j] = '_';
                }
            }
        }
    }

    // Update the game state
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            board[i][j] = new_board[i][j];
        }
    }
}

int main() {
    // Initialize the game state
    char board[MAX_ROWS][MAX_COLS] = {
        {'X', '_', 'X', '_', '_'},
        {'_', 'X', 'X', '_', '_'},
        {'_', '_', 'X', 'X', '_'},
        {'_', '_', '_', 'X', 'X'},
        {'_', '_', '_', '_', 'X'}
    };

    // Print the initial state of the game
    print_state(board);

    // Iterate through the game
    for (int i = 0; i < MAX_ITERATIONS; i++) {
        // Update the game state
        update_state(board);

        // Print the updated state of the game
        print_state(board);
    }

    return 0;
}