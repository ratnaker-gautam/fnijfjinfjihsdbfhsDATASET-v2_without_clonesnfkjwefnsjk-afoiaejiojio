//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the size of the board
#define BOARD_SIZE 10

// Define the initial state of the board
int board[BOARD_SIZE][BOARD_SIZE] = {
    {1, 0, 0, 1, 0, 0, 0, 0, 0, 1},
    {0, 1, 0, 1, 0, 0, 0, 0, 0, 0},
    {0, 0, 1, 0, 1, 0, 0, 0, 0, 0},
    {0, 1, 0, 0, 1, 0, 0, 0, 0, 1},
    {0, 0, 0, 0, 1, 0, 0, 0, 0, 1},
    {0, 0, 0, 1, 0, 1, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 1, 0, 0, 0, 1},
    {0, 0, 0, 0, 0, 0, 1, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 1, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 1, 0}
};

// Function to calculate the next state of the board
void next_state(int board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            int neighbors = 0;
            
            // Count the number of live neighbors
            for (int k = -1; k < 2; k++) {
                for (int l = -1; l < 2; l++) {
                    if ((i + k >= 0) && (i + k < BOARD_SIZE) && (j + l >= 0) && (j + l < BOARD_SIZE) && (board[i + k][j + l] == 1)) {
                        neighbors++;
                    }
                }
            }
            
            // Update the next state of the board
            if (board[i][j] == 1 && (neighbors < 2 || neighbors > 3)) {
                board[i][j] = 0;
            } else if (board[i][j] == 0 && neighbors == 3) {
                board[i][j] = 1;
            }
        }
    }
}

// Function to simulate the game of life
void simulate() {
    // Initialize the board
    int board_copy[BOARD_SIZE][BOARD_SIZE];
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board_copy[i][j] = board[i][j];
        }
    }
    
    // Simulate the game of life for 100 iterations
    for (int i = 0; i < 100; i++) {
        // Calculate the next state of the board
        next_state(board_copy);
        
        // Copy the board back to the original board
        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                board[i][j] = board_copy[i][j];
            }
        }
    }
    
    // Print the final state of the board
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));
    
    // Call the simulate function
    simulate();
    
    return 0;
}