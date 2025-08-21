//Falcon2-11B DATASET v1.0 Category: Sudoku solver ; Style: shocked
#include <stdio.h>
#include <stdlib.h>

// Define a 2D array to represent a Sudoku grid
#define BOARD_SIZE 9

typedef struct {
    int value;
    int row;
    int col;
} SudokuCell;

typedef struct {
    SudokuCell cells[BOARD_SIZE][BOARD_SIZE];
    int solved;
} SudokuBoard;

void printSudokuBoard(SudokuBoard* board) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board->solved) {
                printf("%d ", board->cells[i][j].value);
            } else {
                printf("_ ");
            }
        }
        printf("\n");
    }
}

void printSudokuCell(SudokuBoard* board, int row, int col) {
    if (board->solved) {
        printf("%d ", board->cells[row][col].value);
    } else {
        printf("_ ");
    }
}

void solveSudoku(SudokuBoard* board) {
    // Check if the Sudoku board is already solved
    if (board->solved) {
        return;
    }

    // Choose an unsolved cell
    int row = 0, col = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (!board->solved) {
                row = i;
                col = j;
                break;
            }
        }
    }

    // Solve the Sudoku board using backtracking
    solveSudokuHelper(board, row, col);
}

void solveSudokuHelper(SudokuBoard* board, int row, int col) {
    if (row == BOARD_SIZE && col == BOARD_SIZE) {
        board->solved = 1;
        return;
    }

    int num = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board->cells[i][j].value == 0) {
                num = i * BOARD_SIZE + j + 1;
                if (isValid(board, row, col, num)) {
                    board->cells[row][col].value = num;
                    solveSudokuHelper(board, row + 1, col);
                    solveSudokuHelper(board, row, col + 1);
                    solveSudokuHelper(board, row + 1, col + 1);
                    board->cells[row][col].value = 0;
                }
            }
        }
    }
}

int isValid(SudokuBoard* board, int row, int col, int num) {
    int i, j;
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            if (board->cells[i][j].value == num && i!= row && j!= col) {
                return 0;
            }
        }
    }
    for (i = 0; i < BOARD_SIZE; i++) {
        if (board->cells[i][col].value == num && i!= row) {
            return 0;
        }
    }
    for (j = 0; j < BOARD_SIZE; j++) {
        if (board->cells[row][j].value == num && j!= col) {
            return 0;
        }
    }
    return 1;
}

int main() {
    SudokuBoard board;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board.cells[i][j].value = 0;
            board.cells[i][j].row = 0;
            board.cells[i][j].col = 0;
        }
    }
    board.solved = 0;

    solveSudoku(&board);
    printSudokuBoard(&board);

    return 0;
}