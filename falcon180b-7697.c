//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 9
#define COLS 9
#define BOX_SIZE 3
#define NUM_BOXES (ROWS / BOX_SIZE)

int board[ROWS][COLS];

void print_board(void)
{
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void generate_board(void)
{
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            board[i][j] = 0;
        }
    }
}

int is_valid(int row, int col, int num)
{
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
    int box_row = row - row % BOX_SIZE;
    int box_col = col - col % BOX_SIZE;
    for (i = box_row; i < box_row + BOX_SIZE; i++) {
        for (j = box_col; j < box_col + BOX_SIZE; j++) {
            if (board[i][j] == num) {
                return 0;
            }
        }
    }
    return 1;
}

void solve_board(void)
{
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (board[i][j] == 0) {
                int num = 1;
                while (!is_valid(i, j, num)) {
                    num++;
                }
                board[i][j] = num;
            }
        }
    }
}

int main(void)
{
    srand(time(NULL));
    generate_board();
    solve_board();
    print_board();
    return 0;
}