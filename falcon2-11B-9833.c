//Falcon2-11B DATASET v1.0 Category: Sudoku solver ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>

// Define a struct to represent a Sudoku board
struct SudokuBoard {
    int board[9][9];
};

// Function to solve a Sudoku board
void solveSudoku(struct SudokuBoard* board) {
    // Check if board is already solved
    if (isSolved(board)) {
        printf("Sudoku board is already solved.\n");
        return;
    }

    // Try different values for each empty cell
    for (int row = 0; row < 9; row++) {
        for (int col = 0; col < 9; col++) {
            // Check if cell is empty
            if (board->board[row][col] == 0) {
                // Check if value is valid for this cell
                if (isValidValue(board, row, col, 1)) {
                    // Try the value for the cell
                    board->board[row][col] = 1;

                    // Recursively solve the board
                    solveSudoku(board);

                    // Backtrack if solution was not found
                    if (isSolved(board)) {
                        // Found a valid solution
                        break;
                    }

                    // Reset the cell to 0
                    board->board[row][col] = 0;
                }
            }
        }
    }
}

// Function to check if a Sudoku board is solved
int isSolved(struct SudokuBoard* board) {
    // Check each row for a unique value
    for (int row = 0; row < 9; row++) {
        int values[10] = {0};
        for (int col = 0; col < 9; col++) {
            if (board->board[row][col] == 0) {
                continue;
            }
            if (values[board->board[row][col]] > 0) {
                return 0;
            }
            values[board->board[row][col]]++;
        }
    }

    // Check each column for a unique value
    for (int col = 0; col < 9; col++) {
        int values[10] = {0};
        for (int row = 0; row < 9; row++) {
            if (board->board[row][col] == 0) {
                continue;
            }
            if (values[board->board[row][col]] > 0) {
                return 0;
            }
            values[board->board[row][col]]++;
        }
    }

    // Check each 3x3 box for a unique value
    for (int row = 0; row < 3; row++) {
        for (int col = 0; col < 3; col++) {
            int values[10] = {0};
            for (int row2 = row * 3; row2 < (row * 3) + 3; row2++) {
                for (int col2 = col * 3; col2 < (col * 3) + 3; col2++) {
                    if (board->board[row2][col2] == 0) {
                        continue;
                    }
                    if (values[board->board[row2][col2]] > 0) {
                        return 0;
                    }
                    values[board->board[row2][col2]]++;
                }
            }
        }
    }

    return 1;
}

// Function to check if a value is valid for a cell
int isValidValue(struct SudokuBoard* board, int row, int col, int value) {
    // Check if value is already used in this row
    if (board->board[row][col]!= 0) {
        return 0;
    }

    // Check if value is already used in this column
    for (int col2 = 0; col2 < 9; col2++) {
        if (board->board[row][col2] == value) {
            return 0;
        }
    }

    // Check if value is already used in this 3x3 box
    int boxRow = row - row % 3;
    int boxCol = col - col % 3;
    for (int row2 = boxRow * 3; row2 < (boxRow * 3) + 3; row2++) {
        for (int col2 = boxCol * 3; col2 < (boxCol * 3) + 3; col2++) {
            if (board->board[row2][col2] == value) {
                return 0;
            }
        }
    }

    return 1;
}

int main() {
    // Create a Sudoku board
    struct SudokuBoard board;

    // Initialize the board with some values
    for (int row = 0; row < 9; row++) {
        for (int col = 0; col < 9; col++) {
            board.board[row][col] = (row * 9 + col) % 10 + 1;
        }
    }

    // Solve the board
    solveSudoku(&board);

    // Print the solved board
    printf("Solved Sudoku board:\n");
    for (int row = 0; row < 9; row++) {
        for (int col = 0; col < 9; col++) {
            printf("%d ", board.board[row][col]);
        }
        printf("\n");
    }

    return 0;
}