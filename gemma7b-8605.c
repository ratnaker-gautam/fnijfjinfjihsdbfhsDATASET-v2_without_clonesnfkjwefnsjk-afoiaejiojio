//Gemma-7B DATASET v1.0 Category: Sudoku solver ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 9

typedef struct SudokuBoard {
    int **board;
    int size;
    int solved;
} SudokuBoard;

SudokuBoard *sudoku_board_init(int size) {
    SudokuBoard *board = malloc(sizeof(SudokuBoard));
    board->board = malloc(sizeof(int *) * size);
    for (int i = 0; i < size; i++) {
        board->board[i] = malloc(sizeof(int) * size);
    }
    board->size = size;
    board->solved = 0;
    return board;
}

void sudoku_board_set(SudokuBoard *board, int row, int col, int value) {
    board->board[row][col] = value;
}

int sudoku_board_get(SudokuBoard *board, int row, int col) {
    return board->board[row][col];
}

void sudoku_board_solve(SudokuBoard *board) {
    if (board->solved) return;

    for (int r = 0; r < board->size; r++) {
        for (int c = 0; c < board->size; c++) {
            if (sudoku_board_get(board, r, c) == 0) {
                for (int v = 1; v <= board->size; v++) {
                    if (sudoku_board_valid(board, r, c, v) && sudoku_board_available(board, r, c, v)) {
                        sudoku_board_set(board, r, c, v);
                        sudoku_board_solve(board);
                        sudoku_board_unset(board, r, c, v);
                    }
                }
            }
        }
    }

    board->solved = 1;
}

int sudoku_board_valid(SudokuBoard *board, int row, int col, int value) {
    for (int r = 0; r < board->size; r++) {
        if (sudoku_board_get(board, r, col) == value) return 0;
    }

    for (int c = 0; c < board->size; c++) {
        if (sudoku_board_get(board, row, c) == value) return 0;
    }

    int box_start = row - row % 3;
    int box_end = box_start + 2;
    for (int b = box_start; b <= box_end; b++) {
        for (int c = box_start; c <= box_end; c++) {
            if (sudoku_board_get(board, b, c) == value) return 0;
        }
    }

    return 1;
}

int sudoku_board_available(SudokuBoard *board, int row, int col, int value) {
    return !sudoku_board_valid(board, row, col, value);
}

void sudoku_board_unset(SudokuBoard *board, int row, int col, int value) {
    sudoku_board_set(board, row, col, 0);
}

int main() {
    SudokuBoard *board = sudoku_board_init(BOARD_SIZE);
    sudoku_board_set(board, 0, 0, 5);
    sudoku_board_set(board, 0, 1, 3);
    sudoku_board_set(board, 0, 2, 4);
    sudoku_board_set(board, 1, 0, 6);
    sudoku_board_set(board, 1, 1, 8);
    sudoku_board_set(board, 1, 2, 2);
    sudoku_board_set(board, 2, 0, 1);
    sudoku_board_set(board, 2, 1, 9);
    sudoku_board_set(board, 2, 2, 7);

    sudoku_board_solve(board);

    for (int r = 0; r < board->size; r++) {
        for (int c = 0; c < board->size; c++) {
            printf("%d ", sudoku_board_get(board, r, c));
        }
        printf("\n");
    }

    return 0;
}