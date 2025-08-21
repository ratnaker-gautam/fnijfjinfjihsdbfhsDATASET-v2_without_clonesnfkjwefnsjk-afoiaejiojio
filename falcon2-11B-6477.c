//Falcon2-11B DATASET v1.0 Category: Sudoku solver ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int row;
    int col;
    char value;
} cell_t;

typedef struct {
    cell_t board[9];
} board_t;

void print_board(board_t *board) {
    int i, j;
    for (i = 0; i < 9; i++) {
        for (j = 0; j < 9; j++) {
            printf("%c ", board->board[i].value);
        }
        printf("\n");
    }
}

void solve_sudoku(board_t *board) {
    int i, j;
    int row, col;
    int possible_values[10] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    int possible_rows[9] = {0, 0, 0, 0, 0, 0, 0, 0, 0};
    int possible_cols[9] = {0, 0, 0, 0, 0, 0, 0, 0, 0};
    int possible_squares[9] = {0, 0, 0, 0, 0, 0, 0, 0, 0};

    for (i = 0; i < 9; i++) {
        for (j = 0; j < 9; j++) {
            if (board->board[i].value == 0) {
                continue;
            }

            row = board->board[i].row;
            col = board->board[i].col;

            for (int k = 0; k < 9; k++) {
                if (board->board[k].row == row && board->board[k].col == col) {
                    continue;
                }

                possible_values[board->board[k].value] = 0;
            }

            for (int k = 0; k < 9; k++) {
                if (board->board[k].row == row || board->board[k].col == col) {
                    continue;
                }

                possible_values[board->board[k].value] = 0;
            }

            for (int k = 0; k < 9; k++) {
                if ((row / 3) * 3 + (col / 3) == k) {
                    continue;
                }

                possible_values[board->board[k].value] = 0;
            }

            if (possible_values[board->board[i].value] == 1) {
                board->board[i].value = '1';
                solve_sudoku(board);
                board->board[i].value = '0';
            }
        }
    }
}

int main() {
    board_t board;
    cell_t temp;
    char input[10];

    print_board(&board);

    while (1) {
        printf("\nEnter a row and column number (1-9) to solve the puzzle, or 'q' to quit: ");
        scanf("%s", input);

        if (strcmp(input, "q") == 0) {
            return 0;
        }

        sscanf(input, "%d %d", &temp.row, &temp.col);

        if (temp.row < 1 || temp.row > 9 || temp.col < 1 || temp.col > 9) {
            printf("Invalid input!\n");
            continue;
        }

        board.board[temp.row - 1].value = '0';
        solve_sudoku(&board);
        board.board[temp.row - 1].value = '.';

        print_board(&board);
    }

    return 0;
}