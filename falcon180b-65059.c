//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 9
#define COLS 9
#define N 81

int board[ROWS][COLS];
int solution[ROWS][COLS];
int count = 0;
int num_solutions = 0;

void print_board(int board[ROWS][COLS]) {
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
        if (board[i][col] == num) {
            return 0;
        }
    }
    for (j = 0; j < COLS; j++) {
        if (board[row][j] == num) {
            return 0;
        }
    }
    int box_row = (row / 3) * 3;
    int box_col = (col / 3) * 3;
    for (i = box_row; i < box_row + 3; i++) {
        for (j = box_col; j < box_col + 3; j++) {
            if (board[i][j] == num) {
                return 0;
            }
        }
    }
    return 1;
}

void backtrack(int row, int col) {
    if (row == ROWS - 1 && col == COLS - 1) {
        num_solutions++;
        printf("Solution #%d:\n", num_solutions);
        print_board(solution);
        printf("\n");
    } else {
        int i;
        for (i = 1; i <= N; i++) {
            if (is_valid(row, col, i)) {
                solution[row][col] = i;
                backtrack(row + 1, col + 1);
            }
        }
    }
}

int main() {
    srand(time(NULL));
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = rand() % 9 + 1;
        }
    }
    printf("Initial board:\n");
    print_board(board);
    backtrack(0, 0);
    return 0;
}