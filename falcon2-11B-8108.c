//Falcon2-11B DATASET v1.0 Category: Sudoku solver ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 9

typedef struct {
    int num;
    int row;
    int col;
} Cell;

typedef struct {
    int board[MAX_SIZE][MAX_SIZE];
    int nums[MAX_SIZE * MAX_SIZE];
    int rows;
    int cols;
    int curr_row;
    int curr_col;
    int curr_num;
} Sudoku;

void print_board(Sudoku *sudoku) {
    int i, j;
    printf("  123 456 789\n");
    for (i = 0; i < sudoku->rows; i++) {
        printf("+--+--+--+\n");
        for (j = 0; j < sudoku->cols; j++) {
            if (sudoku->board[i][j]!= 0) {
                printf("|%2d ", sudoku->board[i][j]);
            } else {
                printf("|   |");
            }
        }
        printf("|\n");
    }
    printf("+--+--+--+\n");
    printf("  123 456 789\n");
}

void init_sudoku(Sudoku *sudoku) {
    int i, j;
    for (i = 0; i < sudoku->rows; i++) {
        for (j = 0; j < sudoku->cols; j++) {
            sudoku->board[i][j] = 0;
        }
    }
    for (i = 0; i < MAX_SIZE * MAX_SIZE; i++) {
        sudoku->nums[i] = 0;
    }
    sudoku->rows = MAX_SIZE;
    sudoku->cols = MAX_SIZE;
    sudoku->curr_row = 0;
    sudoku->curr_col = 0;
    sudoku->curr_num = 0;
}

void solve_sudoku(Sudoku *sudoku) {
    int i, j;
    for (i = 0; i < sudoku->rows; i++) {
        for (j = 0; j < sudoku->cols; j++) {
            if (sudoku->board[i][j] == 0) {
                solve_cell(sudoku, i, j);
                if (sudoku->curr_num == MAX_SIZE * MAX_SIZE) {
                    return;
                }
            }
        }
    }
}

void solve_cell(Sudoku *sudoku, int row, int col) {
    int i, j;
    for (i = 0; i < sudoku->rows; i++) {
        for (j = 0; j < sudoku->cols; j++) {
            if (sudoku->board[i][j] == 0) {
                sudoku->curr_row = i;
                sudoku->curr_col = j;
                sudoku->curr_num = sudoku->nums[i * sudoku->cols + j];
                return;
            }
        }
    }
    for (i = 0; i < sudoku->rows; i++) {
        for (j = 0; j < sudoku->cols; j++) {
            if (sudoku->board[i][j] == 0) {
                sudoku->curr_row = i;
                sudoku->curr_col = j;
                sudoku->curr_num = sudoku->nums[i * sudoku->cols + j];
                return;
            }
        }
    }
    printf("Error: Sudoku puzzle is invalid!\n");
    exit(1);
}

int main() {
    Sudoku sudoku;
    init_sudoku(&sudoku);
    solve_sudoku(&sudoku);
    print_board(&sudoku);
    return 0;
}