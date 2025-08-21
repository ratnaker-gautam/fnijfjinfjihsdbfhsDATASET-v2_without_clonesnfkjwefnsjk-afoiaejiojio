//GPT-4o-mini DATASET v1.0 Category: Sudoku solver ; Style: configurable
#include <stdio.h>
#include <stdbool.h>

#define SIZE 9 // Configurable: Change this to support different sizes

// Function prototypes
void printBoard(int board[SIZE][SIZE]);
bool isSafe(int board[SIZE][SIZE], int row, int col, int num);
bool solveSudoku(int board[SIZE][SIZE]);
bool findEmptyPosition(int board[SIZE][SIZE], int *row, int *col);

int main() {
    // Sample Sudoku puzzle (0 represents empty cells)
    int board[SIZE][SIZE] = {
        {5, 3, 0, 0, 7, 0, 0, 0, 0},
        {6, 0, 0, 1, 9, 5, 0, 0, 0},
        {0, 9, 8, 0, 0, 0, 0, 6, 0},
        {8, 0, 0, 0, 6, 0, 0, 0, 3},
        {4, 0, 0, 8, 0, 3, 0, 0, 1},
        {7, 0, 0, 0, 2, 0, 0, 0, 6},
        {0, 6, 0, 0, 0, 0, 2, 8, 0},
        {0, 0, 0, 4, 1, 9, 0, 0, 5},
        {0, 0, 0, 0, 8, 0, 0, 7, 9}
    };

    if (solveSudoku(board)) {
        printBoard(board);
    } else {
        printf("No solution exists\n");
    }

    return 0;
}

void printBoard(int board[SIZE][SIZE]) {
    for (int r = 0; r < SIZE; r++) {
        for (int d = 0; d < SIZE; d++) {
            printf("%d ", board[r][d]);
        }
        printf("\n");
    }
}

bool isSafe(int board[SIZE][SIZE], int row, int col, int num) {
    // Check if 'num' is not in the current row and column
    for (int x = 0; x < SIZE; x++) {
        if (board[row][x] == num || board[x][col] == num) {
            return false;
        }
    }

    // Check the box
    int boxSize = 3; // Assuming a 9x9 Sudoku
    int boxRowStart = row - row % boxSize;
    int boxColStart = col - col % boxSize;

    for (int r = 0; r < boxSize; r++) {
        for (int d = 0; d < boxSize; d++) {
            if (board[r + boxRowStart][d + boxColStart] == num) {
                return false;
            }
        }
    }

    return true;
}

bool findEmptyPosition(int board[SIZE][SIZE], int *row, int *col) {
    for (*row = 0; *row < SIZE; (*row)++) {
        for (*col = 0; *col < SIZE; (*col)++) {
            if (board[*row][*col] == 0) {
                return true;
            }
        }
    }
    return false;
}

bool solveSudoku(int board[SIZE][SIZE]) {
    int row, col;

    // If there is no empty position, we are done
    if (!findEmptyPosition(board, &row, &col)) {
        return true;
    }

    // Attempt to place digits 1 to 9
    for (int num = 1; num <= 9; num++) {
        if (isSafe(board, row, col, num)) {
            board[row][col] = num; // Assigning the number

            if (solveSudoku(board)) {
                return true;
            }
            // Backtrack
            board[row][col] = 0; // Reset on backtrack
        }
    }

    return false; // Trigger backtracking
}