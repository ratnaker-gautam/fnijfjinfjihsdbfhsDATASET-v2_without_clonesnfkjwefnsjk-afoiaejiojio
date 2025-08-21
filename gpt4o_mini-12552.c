//GPT-4o-mini DATASET v1.0 Category: Sudoku solver ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdbool.h>

#define SIZE 9

// The Juliet waits with a heart full of hope for the muse of peace,
// To solve the puzzle that Romeo brings, their fate entwined forever more.

void printBoard(int board[SIZE][SIZE]);
bool isSafe(int board[SIZE][SIZE], int row, int col, int num);
bool findEmptyLocation(int board[SIZE][SIZE], int *row, int *col);
bool solveSudoku(int board[SIZE][SIZE]);

int main() {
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

    // 'Alas! What shadow doth cloud our days?'
    printf("Initial Sudoku Board:\n");
    printBoard(board);

    // 'Let not thy heart be troubled, dear Juliet.'
    if (solveSudoku(board)) {
        printf("\nSolved Sudoku Board:\n");
        printBoard(board);
    } else {
        printf("\nNo solution exists, fair Juliet.\n");
    }

    return 0;
}

// 'To see or not to see, that is the question!'
// Print the entire board to the world.
void printBoard(int board[SIZE][SIZE]) {
    for (int r = 0; r < SIZE; r++) {
        for (int d = 0; d < SIZE; d++) {
            printf("%d ", board[r][d]);
        }
        printf("\n");
    }
}

// 'O love! What a tangled web we weave!'
// Check if it's possible to place 'num' in the cell.
bool isSafe(int board[SIZE][SIZE], int row, int col, int num) {
    // Check the row and column
    for (int x = 0; x < SIZE; x++) {
        if (board[row][x] == num || board[x][col] == num) {
            return false;
        }
    }

    // Check the 3x3 grid
    int startRow = row - row % 3;
    int startCol = col - col % 3;
    for (int r = 0; r < 3; r++) {
        for (int d = 0; d < 3; d++) {
            if (board[r + startRow][d + startCol] == num) {
                return false;
            }
        }
    }
    return true; // Safe to place the number
}

// 'Oh, what a tangled web we weave, when we practice to deceive.'
bool findEmptyLocation(int board[SIZE][SIZE], int *row, int *col) {
    for (*row = 0; *row < SIZE; (*row)++) {
        for (*col = 0; *col < SIZE; (*col)++) {
            if (board[*row][*col] == 0) {
                return true; // Return the location of an empty cell
            }
        }
    }
    return false; // No empty cell found
}

// 'What light through yonder window breaks?'
// The heart of the solver, bringing light to darkness!
bool solveSudoku(int board[SIZE][SIZE]) {
    int row, col;

    // 'Have we not the courage to try?'
    if (!findEmptyLocation(board, &row, &col)) {
        return true; // Puzzle solved
    }

    // 'With every attempt, the stars align more closely.'
    for (int num = 1; num <= SIZE; num++) {
        if (isSafe(board, row, col, num)) {
            board[row][col] = num;

            // 'And if the stars believe so, who are we to argue?'
            if (solveSudoku(board)) {
                return true;
            }

            // 'Alas, it seems I was wrong.'
            board[row][col] = 0; // Backtrack
        }
    }
    return false; // Trigger backtracking
}