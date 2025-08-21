//Falcon2-11B DATASET v1.0 Category: Checkers Game ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int row;
    int col;
} BoardCell;

typedef struct {
    BoardCell cells[8];
} Board;

void print_board(Board board) {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            printf("%d", board.cells[i].row * 8 + j + 1);
        }
        printf("\n");
    }
}

int main() {
    Board board;
    BoardCell cell;

    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            board.cells[i].row = i + 1;
            board.cells[i].col = j + 1;
        }
    }

    print_board(board);

    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            cell.row = i + 1;
            cell.col = j + 1;

            printf("Move from cell (%d, %d) to cell (%d, %d)\n", cell.row, cell.col, cell.row, cell.col);

            board.cells[i].row = i + 1;
            board.cells[i].col = j + 1;
        }
    }

    print_board(board);

    return 0;
}