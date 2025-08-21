//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 9
#define COLS 9

int board[ROWS][COLS];

void init_board() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = 0;
        }
    }
}

void print_board() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int is_valid(int row, int col, int num) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (i == row && j == col)
                continue;
            if (board[i][j] == num)
                return 0;
        }
    }
    return 1;
}

int search_empty() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (board[i][j] == 0)
                return 1;
        }
    }
    return 0;
}

void solve_sudoku() {
    int i, j, num;
    srand(time(NULL));
    init_board();
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (board[i][j] == 0) {
                do {
                    num = rand() % 9 + 1;
                } while (!is_valid(i, j, num));
                board[i][j] = num;
            }
        }
    }
    print_board();
}

int main() {
    solve_sudoku();
    return 0;
}