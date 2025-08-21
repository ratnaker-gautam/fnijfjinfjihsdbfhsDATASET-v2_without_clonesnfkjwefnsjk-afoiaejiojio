//Falcon2-11B DATASET v1.0 Category: Sudoku solver ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 9

// Represents a single Sudoku cell
typedef struct {
    int value;
    int candidates[9];
} SudokuCell;

// Represents the Sudoku board
typedef struct {
    SudokuCell cells[BOARD_SIZE];
} SudokuBoard;

// Solves the given Sudoku puzzle using backtracking
SudokuBoard solveSudoku(SudokuBoard board) {
    // Check if the puzzle is already solved
    if (checkSolution(board)) {
        return board;
    }

    // Iterate over each cell in the puzzle
    for (int row = 0; row < BOARD_SIZE; row++) {
        for (int col = 0; col < BOARD_SIZE; col++) {
            // Find the next empty cell
            int emptyCell = findEmptyCell(board, row, col);

            // If there is no empty cell, the puzzle is unsolvable
            if (emptyCell == -1) {
                return board;
            }

            // Try all possible values for the empty cell
            for (int value = 1; value <= BOARD_SIZE; value++) {
                // Create a new board with the current cell value
                SudokuBoard newBoard = board;
                newBoard.cells[emptyCell].value = value;

                // Solve the new board using backtracking
                newBoard = solveSudoku(newBoard);

                // If the new board is solved, return it
                if (checkSolution(newBoard)) {
                    return newBoard;
                }

                // If the current cell value doesn't work, backtrack and try another value
                newBoard.cells[emptyCell].value = 0;
            }
        }
    }

    // If no solution is found, the puzzle is unsolvable
    return board;
}

// Checks if the given Sudoku puzzle is solved
int checkSolution(SudokuBoard board) {
    // Check each cell for a valid solution
    for (int row = 0; row < BOARD_SIZE; row++) {
        for (int col = 0; col < BOARD_SIZE; col++) {
            // Check if the current cell has a value that is already used in the row or column
            if (board.cells[row].value!= 0 && board.cells[row].candidates[board.cells[row].value - 1]!= 0) {
                return 0;
            }

            // Check if the current cell has a value that is already used in the box
            for (int i = row - row % 3; i < row + row % 3; i++) {
                for (int j = col - col % 3; j < col + col % 3; j++) {
                    if (i!= row && j!= col && board.cells[i].value!= 0 && board.cells[i].candidates[board.cells[i].value - 1]!= 0) {
                        return 0;
                    }
                }
            }
        }
    }

    // If no invalid cells are found, the puzzle is solved
    return 1;
}

// Finds the first empty cell in the given Sudoku puzzle
int findEmptyCell(SudokuBoard board, int row, int col) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board.cells[i].value == 0) {
            board.cells[i].candidates[board.cells[i].value] = 1;
            return i;
        }
    }

    // If no empty cell is found, return -1
    return -1;
}

int main() {
    // Create a new Sudoku puzzle
    SudokuBoard puzzle = {
        {
            {0, {1, 2, 3, 4, 5, 6, 7, 8, 9}},
            {0, {1, 2, 3, 4, 5, 6, 7, 8, 9}},
            {0, {1, 2, 3, 4, 5, 6, 7, 8, 9}},
            {0, {1, 2, 3, 4, 5, 6, 7, 8, 9}},
            {0, {1, 2, 3, 4, 5, 6, 7, 8, 9}},
            {0, {1, 2, 3, 4, 5, 6, 7, 8, 9}},
            {0, {1, 2, 3, 4, 5, 6, 7, 8, 9}},
            {0, {1, 2, 3, 4, 5, 6, 7, 8, 9}},
            {0, {1, 2, 3, 4, 5, 6, 7, 8, 9}}
        }
    };

    // Solve the puzzle
    SudokuBoard solution = solveSudoku(puzzle);

    // Print the solved puzzle
    printf("Solution:\n");
    for (int row = 0; row < BOARD_SIZE; row++) {
        for (int col = 0; col < BOARD_SIZE; col++) {
            printf("%d ", solution.cells[row].value);
        }
        printf("\n");
    }

    return 0;
}