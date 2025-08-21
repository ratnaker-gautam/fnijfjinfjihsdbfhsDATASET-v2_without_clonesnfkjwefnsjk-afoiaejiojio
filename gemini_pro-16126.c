//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define the size of the game board
#define ROWS 20
#define COLS 20

// Define the number of generations to simulate
#define GENERATIONS 100

// Define the game board
bool board[ROWS][COLS];

// Define the neighbor offsets
int neighborOffsets[8][2] = {
    {-1, -1}, {-1, 0}, {-1, 1},
    {0, -1}, {0, 1},
    {1, -1}, {1, 0}, {1, 1}
};

// Function to initialize the game board
void initializeBoard() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = false;
        }
    }
}

// Function to get the number of living neighbors for a given cell
int getLivingNeighbors(int row, int col) {
    int count = 0;
    for (int i = 0; i < 8; i++) {
        int neighborRow = row + neighborOffsets[i][0];
        int neighborCol = col + neighborOffsets[i][1];
        if (neighborRow >= 0 && neighborRow < ROWS && neighborCol >= 0 && neighborCol < COLS && board[neighborRow][neighborCol]) {
            count++;
        }
    }
    return count;
}

// Function to update the game board for the next generation
void updateBoard() {
    bool newBoard[ROWS][COLS];
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            int livingNeighbors = getLivingNeighbors(i, j);
            if (board[i][j]) {
                // A living cell with 2 or 3 living neighbors survives
                newBoard[i][j] = (livingNeighbors == 2 || livingNeighbors == 3);
            } else {
                // A dead cell with exactly 3 living neighbors is born
                newBoard[i][j] = (livingNeighbors == 3);
            }
        }
    }
    // Copy the new board over the old board
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = newBoard[i][j];
        }
    }
}

// Function to print the game board
void printBoard() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c", board[i][j] ? 'X' : ' ');
        }
        printf("\n");
    }
}

// Main function
int main() {
    // Initialize the game board
    initializeBoard();

    // Set some initial cells to be alive
    board[10][10] = true;
    board[11][11] = true;
    board[12][12] = true;

    // Simulate the game for a number of generations
    for (int i = 0; i < GENERATIONS; i++) {
        // Update the game board
        updateBoard();

        // Print the game board
        printBoard();

        // Wait for a key press
        printf("Press any key to continue...");
        getchar();
    }

    return 0;
}