//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define the game board size
#define BOARD_SIZE 10

// Define the number of generations to simulate
#define GENERATIONS 100

// Create the game board
bool board[BOARD_SIZE][BOARD_SIZE];

// Initialize the game board with random values
void initialize_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = (rand() % 2) == 1;
        }
    }
}

// Print the game board to the console
void print_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c", board[i][j] ? 'O' : '.');
        }
        printf("\n");
    }
    printf("\n");
}

// Update the game board based on the rules of the Game of Life
void update_board() {
    // Create a temporary board to store the new values
    bool new_board[BOARD_SIZE][BOARD_SIZE];

    // Iterate over each cell in the game board
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            // Count the number of living neighbors
            int neighbors = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if (i + k >= 0 && i + k < BOARD_SIZE && j + l >= 0 && j + l < BOARD_SIZE && !(k == 0 && l == 0)) {
                        neighbors += board[i + k][j + l];
                    }
                }
            }

            // Apply the rules of the Game of Life
            if (board[i][j]) {
                new_board[i][j] = (neighbors == 2 || neighbors == 3);
            } else {
                new_board[i][j] = (neighbors == 3);
            }
        }
    }

    // Copy the new values to the game board
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = new_board[i][j];
        }
    }
}

// Run the Game of Life simulation
void run_simulation() {
    // Initialize the game board
    initialize_board();

    // Print the initial game board
    print_board();

    // Update the game board for the specified number of generations
    for (int i = 0; i < GENERATIONS; i++) {
        update_board();
        print_board();
    }
}

int main() {
    // Run the Game of Life simulation
    run_simulation();

    return 0;
}