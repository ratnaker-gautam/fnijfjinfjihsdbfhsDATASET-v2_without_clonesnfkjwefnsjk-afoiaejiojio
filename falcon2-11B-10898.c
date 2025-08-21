//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define SIZE 100
#define ALIVE 1
#define DEAD 0

// Multidimensional array to represent the game board
int board[SIZE][SIZE];

// Function to check if a given cell is alive or dead
bool isAlive(int x, int y) {
    return board[x][y] == ALIVE;
}

// Function to update the state of a given cell based on the game rules
void updateCell(int x, int y, int neighbors) {
    if (isAlive(x, y)) {
        if (neighbors < 2 || neighbors > 3) {
            board[x][y] = DEAD;
        } else {
            board[x][y] = ALIVE;
        }
    } else {
        if (neighbors == 3) {
            board[x][y] = ALIVE;
        }
    }
}

// Function to print the current state of the game board
void printBoard() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

// Main function to run the Game of Life simulation
int main() {
    // Initialize the game board with random initial states
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = (rand() % 2) == 0? ALIVE : DEAD;
        }
    }

    // Print the initial state of the game board
    printf("Initial state:\n");
    printBoard();

    // Run the Game of Life simulation
    for (int i = 0; i < 100; i++) {
        // Check the state of each cell in the game board
        for (int x = 0; x < SIZE; x++) {
            for (int y = 0; y < SIZE; y++) {
                int neighbors = 0;

                // Count the number of alive neighbors for each cell
                if (isAlive(x - 1, y - 1)) {
                    neighbors++;
                }
                if (isAlive(x - 1, y)) {
                    neighbors++;
                }
                if (isAlive(x - 1, y + 1)) {
                    neighbors++;
                }
                if (isAlive(x, y - 1)) {
                    neighbors++;
                }
                if (isAlive(x, y + 1)) {
                    neighbors++;
                }
                if (isAlive(x + 1, y - 1)) {
                    neighbors++;
                }
                if (isAlive(x + 1, y)) {
                    neighbors++;
                }
                if (isAlive(x + 1, y + 1)) {
                    neighbors++;
                }

                // Update the state of the cell based on the game rules
                updateCell(x, y, neighbors);
            }
        }

        // Print the updated state of the game board
        printf("Generation %d:\n", i + 1);
        printBoard();
    }

    return 0;
}