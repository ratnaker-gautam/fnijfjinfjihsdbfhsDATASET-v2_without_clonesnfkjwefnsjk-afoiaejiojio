//GEMINI-pro DATASET v1.0 Category: Game of Life ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define ROWS 20
#define COLS 20

// The game board
bool board[ROWS][COLS];
// The next state of the game board
bool next_board[ROWS][COLS];

// Count the number of living neighbors for a given cell
int count_neighbors(int row, int col) {
    int count = 0;
    for (int i = row - 1; i <= row + 1; i++) {
        for (int j = col - 1; j <= col + 1; j++) {
            // Check if the cell is within the bounds of the board
            if (i >= 0 && i < ROWS && j >= 0 && j < COLS) {
                // Check if the cell is alive
                if (board[i][j]) {
                    count++;
                }
            }
        }
    }
    // Subtract 1 if the cell is alive (to avoid counting itself)
    if (board[row][col]) {
        count--;
    }
    return count;
}

// Update the game board to the next state
void update_board() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            // Get the number of living neighbors
            int neighbors = count_neighbors(i, j);
            // Determine the next state of the cell
            if (board[i][j]) {
                if (neighbors < 2 || neighbors > 3) {
                    next_board[i][j] = false;
                } else {
                    next_board[i][j] = true;
                }
            } else {
                if (neighbors == 3) {
                    next_board[i][j] = true;
                } else {
                    next_board[i][j] = false;
                }
            }
        }
    }
    // Copy the next state to the game board
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = next_board[i][j];
        }
    }
}

// Print the game board
void print_board() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c", board[i][j] ? '*' : ' ');
        }
        printf("\n");
    }
}

// Main game loop
int main() {
    // Initialize the game board
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            board[i][j] = false;
        }
    }
    // Set up the initial pattern
    board[10][10] = true;
    board[10][11] = true;
    board[10][12] = true;
    board[11][10] = true;
    board[11][12] = true;
    board[12][10] = true;
    board[12][11] = true;
    board[12][12] = true;
    // Run the game loop
    while (true) {
        print_board();
        update_board();
        getchar();
    }
    return 0;
}