//Falcon2-11B DATASET v1.0 Category: Sudoku solver ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define SIZE 9
#define MAX_VALUE 9
#define MAX_BOARD 100

typedef struct board {
    int values[SIZE][SIZE];
} Board;

void print_board(Board *board);
void solve(Board *board);
void get_empty_cells(Board *board, int *empty_cells);
int value_in_row(int row, int value, Board *board);
int value_in_col(int col, int value, Board *board);
int value_in_box(int row, int col, int value, Board *board);

int main() {
    Board board;
    int empty_cells[SIZE];
    get_empty_cells(&board, empty_cells);
    solve(&board);
    print_board(&board);
    return 0;
}

void print_board(Board *board) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%3d", board->values[i][j]);
            if (j!= SIZE - 1)
                printf("|");
            else
                printf("\n");
        }
        if (i!= SIZE - 1)
            printf("\n");
    }
}

void solve(Board *board) {
    int empty_cells[SIZE];
    get_empty_cells(board, empty_cells);
    for (int i = 0; i < SIZE; i++) {
        if (empty_cells[i]!= 0) {
            int value;
            for (value = 1; value <= MAX_VALUE; value++) {
                if (value_in_row(i, value, board) &&
                    value_in_col(i, value, board) &&
                    value_in_box(i, i, value, board)) {
                    board->values[i][i] = value;
                    solve(board);
                    board->values[i][i] = 0;
                }
            }
        }
    }
}

void get_empty_cells(Board *board, int *empty_cells) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (board->values[i][j] == 0)
                empty_cells[i] = 1;
        }
    }
}

int value_in_row(int row, int value, Board *board) {
    int i;
    for (i = 0; i < SIZE; i++) {
        if (board->values[row][i] == value)
            return 1;
    }
    return 0;
}

int value_in_col(int col, int value, Board *board) {
    int i;
    for (i = 0; i < SIZE; i++) {
        if (board->values[i][col] == value)
            return 1;
    }
    return 0;
}

int value_in_box(int row, int col, int value, Board *board) {
    int i, j;
    if ((row / 3) * 3 <= col && col <= ((row / 3) * 3 + 2)) {
        for (i = 0; i < SIZE; i++) {
            for (j = 0; j < SIZE; j++) {
                if (board->values[i][(row / 3) * 3 + j] == value)
                    return 1;
            }
        }
    }
    return 0;
}