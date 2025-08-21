//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 50
#define COLS 50
#define NEIGHBORS 8

// Define the game board
char board[ROWS][COLS];

// Define the initial state of the game board
void initBoard() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = rand() % 2;
        }
    }
}

// Print the current state of the game board
void printBoard() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (board[i][j] == 1) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

// Calculate the next state of the game board
void nextGeneration() {
    int i, j, neighbors;
    char newBoard[ROWS][COLS];

    // Copy the current state to the new board
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            newBoard[i][j] = board[i][j];
        }
    }

    // Calculate the next state
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            neighbors = 0;

            // Count the number of live neighbors
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    if ((i + k >= 0 && i + k < ROWS) && (j + l >= 0 && j + l < COLS)) {
                        neighbors += newBoard[i + k][j + l];
                    }
                }
            }

            // Apply the rules of the game
            if (board[i][j] == 1 && (neighbors < 2 || neighbors > 3)) {
                newBoard[i][j] = 0;
            } else if (board[i][j] == 0 && neighbors == 3) {
                newBoard[i][j] = 1;
            }
        }
    }

    // Copy the next state to the game board
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = newBoard[i][j];
        }
    }
}

// Main function
int main() {
    srand(time(NULL));
    initBoard();
    int generation = 0;

    while (1) {
        system("clear");
        printBoard();
        printf("\nGeneration: %d", generation);
        nextGeneration();
        generation++;
        usleep(100000);
    }

    return 0;
}