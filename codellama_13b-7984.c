//Code Llama-13B DATASET v1.0 Category: Game of Life ; Style: high level of detail
// Game of Life Example Program
#include <stdio.h>
#include <stdlib.h>

// Define a 2D array to store the game board
#define BOARD_SIZE 100
int board[BOARD_SIZE][BOARD_SIZE];

// Define the number of generations to simulate
#define NUM_GENERATIONS 100

// Define the starting population
#define STARTING_POPULATION 100

// Define the birth and death rules
#define BIRTH_RULE 3
#define DEATH_RULE 2

// Function to initialize the game board
void init_board() {
    // Set all cells to dead
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = 0;
        }
    }
    // Set a random number of cells to alive
    for (int i = 0; i < STARTING_POPULATION; i++) {
        int row = rand() % BOARD_SIZE;
        int col = rand() % BOARD_SIZE;
        board[row][col] = 1;
    }
}

// Function to update the game board
void update_board() {
    // Create a new board to store the next generation
    int next_board[BOARD_SIZE][BOARD_SIZE];
    // Loop over each cell
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            // Count the number of alive neighbors
            int alive_neighbors = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if (board[(i + k + BOARD_SIZE) % BOARD_SIZE][(j + l + BOARD_SIZE) % BOARD_SIZE] == 1) {
                        alive_neighbors++;
                    }
                }
            }
            // Check if the cell should be alive or dead
            if (board[i][j] == 1) {
                if (alive_neighbors < BIRTH_RULE || alive_neighbors > DEATH_RULE) {
                    next_board[i][j] = 0;
                } else {
                    next_board[i][j] = 1;
                }
            } else {
                if (alive_neighbors == BIRTH_RULE) {
                    next_board[i][j] = 1;
                } else {
                    next_board[i][j] = 0;
                }
            }
        }
    }
    // Copy the new board to the current board
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = next_board[i][j];
        }
    }
}

// Function to print the game board
void print_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == 0) {
                printf(" ");
            } else {
                printf("*");
            }
        }
        printf("\n");
    }
}

int main() {
    // Initialize the game board
    init_board();
    // Simulate the game
    for (int i = 0; i < NUM_GENERATIONS; i++) {
        update_board();
        print_board();
    }
    return 0;
}