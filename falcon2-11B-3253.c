//Falcon2-11B DATASET v1.0 Category: Sudoku solver ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct {
    int num;
    bool used;
} Cell;

typedef struct {
    Cell cells[9];
} Board;

bool solveSudoku(Board *board) {
    // Check if board is already solved
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            if (!board->cells[i].used) {
                return false;
            }
        }
    }

    // Find the empty cell
    int emptyCell = -1;
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            if (!board->cells[i].used) {
                emptyCell = i * 9 + j;
                break;
            }
        }
    }

    // If no empty cell found, then board is solved
    if (emptyCell == -1) {
        return true;
    }

    // Find the available numbers for the empty cell
    int nums[10] = {0};
    for (int i = 0; i < 9; i++) {
        if (board->cells[i].used) {
            continue;
        }
        int num = board->cells[i].num;
        if (emptyCell % 3 == i || emptyCell / 3 == i) {
            if (num == 0) {
                nums[0] = num;
            } else if (num == 1) {
                nums[1] = num;
            } else if (num == 2) {
                nums[2] = num;
            } else if (num == 3) {
                nums[3] = num;
            } else if (num == 4) {
                nums[4] = num;
            } else if (num == 5) {
                nums[5] = num;
            } else if (num == 6) {
                nums[6] = num;
            } else if (num == 7) {
                nums[7] = num;
            } else if (num == 8) {
                nums[8] = num;
            }
        }
    }

    // Set the number for the empty cell
    board->cells[emptyCell].num = nums[0];
    board->cells[emptyCell].used = true;

    // Recursively solve the board
    solveSudoku(board);

    // Backtrack if no solution found
    for (int i = 0; i < 9; i++) {
        if (!board->cells[i].used) {
            board->cells[i].used = false;
            solveSudoku(board);
            if (board->cells[i].used) {
                board->cells[i].used = true;
                break;
            }
            board->cells[i].used = true;
        }
    }

    return true;
}

int main() {
    // Create an empty board
    Board board = {
        {
            {0, false},
            {0, false},
            {0, false},
            {0, false},
            {0, false},
            {0, false},
            {0, false},
            {0, false},
            {0, false}
        }
    };

    // Solve the board
    solveSudoku(&board);

    // Print the solved board
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            printf("%d ", board.cells[i].num);
        }
        printf("\n");
    }

    return 0;
}