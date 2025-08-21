//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: curious
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int value;
    int possibilities;
} Cell;

typedef struct {
    Cell grid[9][9];
} Board;

void print_board(Board *board) {
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            if (board->grid[i][j].value != 0)
                printf("%d ", board->grid[i][j].value);
            else
                printf("  ");
        }
        printf("\n");
    }
}

int is_valid(Board *board, int row, int col, int value) {
    for (int i = 0; i < 9; i++) {
        if (board->grid[row][i].value == value || board->grid[i][col].value == value)
            return 0;
    }

    int box_row = row / 3;
    int box_col = col / 3;
    for (int i = box_row * 3; i < box_row * 3 + 3; i++) {
        for (int j = box_col * 3; j < box_col * 3 + 3; j++) {
            if (board->grid[i][j].value == value)
                return 0;
        }
    }

    return 1;
}

int solve(Board *board) {
    for (int row = 0; row < 9; row++) {
        for (int col = 0; col < 9; col++) {
            if (board->grid[row][col].value == 0) {
                for (int value = 1; value <= 9; value++) {
                    if (is_valid(board, row, col, value)) {
                        board->grid[row][col].value = value;
                        if (solve(board))
                            return 1;
                        else
                            board->grid[row][col].value = 0;
                    }
                }

                return 0;
            }
        }
    }

    return 1;
}

int main() {
    Board board;
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            board.grid[i][j].value = 0;
            board.grid[i][j].possibilities = 0b111111111;
        }
    }

    // Set the given values
    board.grid[0][0].value = 5;
    board.grid[0][1].value = 3;
    board.grid[0][4].value = 7;
    board.grid[1][0].value = 6;
    board.grid[1][3].value = 1;
    board.grid[1][4].value = 9;
    board.grid[1][5].value = 5;
    board.grid[2][1].value = 9;
    board.grid[2][2].value = 8;
    board.grid[2][7].value = 1;
    board.grid[3][0].value = 8;
    board.grid[3][4].value = 6;
    board.grid[3][8].value = 3;
    board.grid[4][0].value = 4;
    board.grid[4][3].value = 8;
    board.grid[4][5].value = 3;
    board.grid[4][8].value = 1;
    board.grid[5][0].value = 7;
    board.grid[5][4].value = 2;
    board.grid[5][8].value = 6;
    board.grid[6][1].value = 6;
    board.grid[6][6].value = 2;
    board.grid[6][7].value = 8;
    board.grid[7][3].value = 4;
    board.grid[7][4].value = 1;
    board.grid[7][5].value = 9;
    board.grid[7][8].value = 5;
    board.grid[8][4].value = 8;
    board.grid[8][7].value = 7;
    board.grid[8][8].value = 9;

    if (solve(&board)) {
        print_board(&board);
    } else {
        printf("No solution found!\n");
    }

    return 0;
}