//Falcon2-11B DATASET v1.0 Category: Sudoku solver ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct cell {
    int value;
    char row[3];
    char col[3];
} Cell;

typedef struct board {
    Cell cells[9];
} Board;

int solve_sudoku(Board *board) {
    int row, col;
    int value;

    for (row = 0; row < 9; row++) {
        for (col = 0; col < 9; col++) {
            if (board->cells[row].value == 0) {
                for (value = 1; value <= 9; value++) {
                    if (is_valid_cell(board, row, col, value)) {
                        board->cells[row].value = value;

                        if (solve_sudoku(board)) {
                            return 1;
                        }

                        board->cells[row].value = 0;
                    }
                }
            }
        }
    }

    return 0;
}

int is_valid_cell(Board *board, int row, int col, int value) {
    int i, j;
    for (i = 0; i < 9; i++) {
        if (board->cells[i].value == value) {
            return 0;
        }

        if (board->cells[i].row[col] == value) {
            return 0;
        }

        if (board->cells[i].col[row] == value) {
            return 0;
        }
    }

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            if (board->cells[i].row[j] == value || board->cells[i].col[j] == value) {
                return 0;
            }
        }
    }

    return 1;
}

int main() {
    Board board;
    board.cells[0].value = 5;
    board.cells[0].row[0] = '5';
    board.cells[0].row[1] = '3';
    board.cells[0].row[2] = '.';

    board.cells[1].value = 2;
    board.cells[1].row[0] = '1';
    board.cells[1].row[1] = '.';
    board.cells[1].row[2] = '7';

    board.cells[2].value = 8;
    board.cells[2].row[0] = '.';
    board.cells[2].row[1] = '4';
    board.cells[2].row[2] = '9';

    board.cells[3].value = 6;
    board.cells[3].row[0] = '.';
    board.cells[3].row[1] = '.';
    board.cells[3].row[2] = '.';

    board.cells[4].value = 7;
    board.cells[4].row[0] = '.';
    board.cells[4].row[1] = '.';
    board.cells[4].row[2] = '2';

    board.cells[5].value = 1;
    board.cells[5].row[0] = '.';
    board.cells[5].row[1] = '.';
    board.cells[5].row[2] = '8';

    board.cells[6].value = 9;
    board.cells[6].row[0] = '.';
    board.cells[6].row[1] = '.';
    board.cells[6].row[2] = '6';

    board.cells[7].value = 3;
    board.cells[7].row[0] = '.';
    board.cells[7].row[1] = '.';
    board.cells[7].row[2] = '.';

    board.cells[8].value = 4;
    board.cells[8].row[0] = '.';
    board.cells[8].row[1] = '.';
    board.cells[8].row[2] = '1';

    if (solve_sudoku(&board)) {
        printf("Sudoku solved!\n");

        for (int i = 0; i < 9; i++) {
            for (int j = 0; j < 3; j++) {
                printf("%c", board.cells[i].row[j]);
            }
            printf("\n");
        }
    } else {
        printf("Sudoku not solved.\n");
    }

    return 0;
}