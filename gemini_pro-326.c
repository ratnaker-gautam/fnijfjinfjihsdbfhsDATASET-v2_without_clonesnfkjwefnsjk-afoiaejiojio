//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>

// Watson's board of suspects
char watsonBoard[25][25];

// Holmes' board of deductions
char holmesBoard[25][25];

// Game of Life rules
const int BIRTH_LIMIT = 3;
const int SURVIVAL_LIMIT = 3;
const int DEATH_LIMIT = 2;

// Function to initialize the board with suspects
void initializeBoard() {
    for (int i = 0; i < 25; i++) {
        for (int j = 0; j < 25; j++) {
            watsonBoard[i][j] = (rand() % 2) ? 'X' : ' ';
        }
    }
}

// Function to make an iteration on the board
void iterateBoard() {
    for (int i = 0; i < 25; i++) {
        for (int j = 0; j < 25; j++) {
            int neighbors = 0;

            // Count the number of neighbors
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if (i + k >= 0 && i + k < 25 && j + l >= 0 && j + l < 25 && watsonBoard[i + k][j + l] == 'X') {
                        neighbors++;
                    }
                }
            }

            // Apply the rules
            if (watsonBoard[i][j] == 'X') {
                if (neighbors < DEATH_LIMIT || neighbors > SURVIVAL_LIMIT) {
                    holmesBoard[i][j] = ' ';
                } else {
                    holmesBoard[i][j] = 'X';
                }
            } else {
                if (neighbors == BIRTH_LIMIT) {
                    holmesBoard[i][j] = 'X';
                } else {
                    holmesBoard[i][j] = ' ';
                }
            }
        }
    }

    // Update the Watson's board
    for (int i = 0; i < 25; i++) {
        for (int j = 0; j < 25; j++) {
            watsonBoard[i][j] = holmesBoard[i][j];
        }
    }
}

// Function to print the board
void printBoard() {
    for (int i = 0; i < 25; i++) {
        for (int j = 0; j < 25; j++) {
            printf("%c", watsonBoard[i][j]);
        }
        printf("\n");
    }
}

int main() {
    // Initialize the board
    initializeBoard();

    // Iterate the board
    for (int i = 0; i < 10; i++) {
        iterateBoard();
    }

    // Print the board
    printBoard();

    return 0;
}