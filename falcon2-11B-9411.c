//Falcon2-11B DATASET v1.0 Category: Sudoku solver ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <pthread.h>

#define ROWS 9
#define COLS 9

// Define the Sudoku board as a 2D array of booleans
bool board[ROWS][COLS] = { { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
                         { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
                         { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
                         { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
                         { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
                         { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
                         { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
                         { 0, 0, 0, 0, 0, 0, 0, 0, 0 },
                         { 0, 0, 0, 0, 0, 0, 0, 0, 0 } };

// Function to check if a given cell in the Sudoku board is valid
bool isValid(int row, int col, int value) {
    // Check if the value is already present in the same row or column
    for (int i = 0; i < ROWS; i++) {
        if (board[row][i] == value) {
            return false;
        }
    }
    for (int i = 0; i < COLS; i++) {
        if (board[i][col] == value) {
            return false;
        }
    }
    // Check if the value is already present in the same 3x3 sub-grid
    int x = col / 3;
    int y = row / 3;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[y * 3 + i][x * 3 + j] == value) {
                return false;
            }
        }
    }
    return true;
}

// Function to find an empty cell in the Sudoku board
int findEmptyCell(void) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (board[i][j] == 0) {
                return i * COLS + j;
            }
        }
    }
    return -1;
}

// Function to solve the Sudoku board using backtracking
void solveSudoku(void) {
    // Find an empty cell in the Sudoku board
    int emptyCell = findEmptyCell();
    if (emptyCell == -1) {
        return; // Sudoku board is solved
    }
    int row = emptyCell / COLS;
    int col = emptyCell % COLS;
    for (int value = 1; value <= 9; value++) {
        if (isValid(row, col, value)) {
            board[row][col] = value;
            solveSudoku(); // Recursive call
            if (emptyCell == findEmptyCell()) {
                return; // Backtracking failed, try another value
            }
            board[row][col] = 0; // Backtrack to previous value
        }
    }
    return; // Sudoku board is unsolvable
}

// Function to start the Sudoku solver in a separate thread
void *solveSudokuThread(void *arg) {
    solveSudoku();
    return NULL;
}

// Function to solve the Sudoku board and print the result
void solveSudokuAsync(void) {
    pthread_t solverThread;
    pthread_create(&solverThread, NULL, solveSudokuThread, NULL);
    pthread_join(solverThread, NULL);
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int main(void) {
    solveSudokuAsync();
    return 0;
}