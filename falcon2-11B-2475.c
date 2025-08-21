//Falcon2-11B DATASET v1.0 Category: Game of Life ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// A 2D array representing the game board
int board[100][100];

// Function to print the board
void printBoard(int board[100][100]) {
    for (int i = 0; i < 100; i++) {
        for (int j = 0; j < 100; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

// Function to initialize the board
void initBoard(int board[100][100]) {
    for (int i = 0; i < 100; i++) {
        for (int j = 0; j < 100; j++) {
            board[i][j] = 0;
        }
    }
}

// Function to update the board
void updateBoard(int board[100][100]) {
    // Get current time
    time_t current_time;
    time(&current_time);

    // Generate random number between 0 and 9
    srand(current_time);

    // Iterate over the board
    for (int i = 0; i < 100; i++) {
        for (int j = 0; j < 100; j++) {
            // Get number of live neighbors
            int live_neighbors = 0;
            int neighbors[8] = {
                board[i - 1][j - 1],
                board[i - 1][j],
                board[i - 1][j + 1],
                board[i][j - 1],
                board[i][j + 1],
                board[i + 1][j - 1],
                board[i + 1][j],
                board[i + 1][j + 1]
            };

            // Count live neighbors
            for (int k = 0; k < 8; k++) {
                if (neighbors[k] == 1) {
                    live_neighbors++;
                }
            }

            // Update board cell
            if (board[i][j] == 1 && live_neighbors < 2) {
                board[i][j] = 0;
            } else if (board[i][j] == 0 && live_neighbors == 3) {
                board[i][j] = 1;
            }
        }
    }
}

// Function to run the game
void runGame(int board[100][100]) {
    initBoard(board);
    updateBoard(board);
    printBoard(board);
}

int main() {
    int board[100][100];
    runGame(board);
    return 0;
}