//Falcon2-11B DATASET v1.0 Category: Sudoku solver ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int row;
    int col;
    int value;
} Cell;

typedef struct {
    Cell cells[9];
} Board;

int isValid(Board *board, int row, int col, int value) {
    // Check if the value is already present in the row, column, or block
    int r, c, b;
    for (r = 0; r < 9; r++) {
        if (board->cells[r].value == value) {
            return 0;
        }
    }
    for (c = 0; c < 9; c++) {
        if (board->cells[c].value == value) {
            return 0;
        }
    }
    for (b = 0; b < 3; b++) {
        for (r = 0; r < 3; r++) {
            if (board->cells[3 * r + b].value == value) {
                return 0;
            }
        }
    }
    return 1;
}

int solve(Board *board) {
    int row, col, value, i;
    for (row = 0; row < 9; row++) {
        for (col = 0; col < 9; col++) {
            if (board->cells[row].value == 0) {
                for (value = 1; value <= 9; value++) {
                    if (isValid(board, row, col, value)) {
                        board->cells[row].value = value;
                        if (solve(board)) {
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

int main() {
    Board board;
    board.cells[0].row = 0;
    board.cells[0].col = 0;
    board.cells[0].value = 0;
    board.cells[1].row = 0;
    board.cells[1].col = 1;
    board.cells[1].value = 0;
    board.cells[2].row = 0;
    board.cells[2].col = 2;
    board.cells[2].value = 0;
    board.cells[3].row = 1;
    board.cells[3].col = 0;
    board.cells[3].value = 0;
    board.cells[4].row = 1;
    board.cells[4].col = 1;
    board.cells[4].value = 0;
    board.cells[5].row = 1;
    board.cells[5].col = 2;
    board.cells[5].value = 0;
    board.cells[6].row = 2;
    board.cells[6].col = 0;
    board.cells[6].value = 0;
    board.cells[7].row = 2;
    board.cells[7].col = 1;
    board.cells[7].value = 0;
    board.cells[8].row = 2;
    board.cells[8].col = 2;
    board.cells[8].value = 0;

    solve(&board);

    printf("Sudoku solved!\n");
    for (int i = 0; i < 9; i++) {
        printf("%d", board.cells[i].value);
        if (i!= 8) {
            printf(" ");
        }
    }
    printf("\n");

    return 0;
}