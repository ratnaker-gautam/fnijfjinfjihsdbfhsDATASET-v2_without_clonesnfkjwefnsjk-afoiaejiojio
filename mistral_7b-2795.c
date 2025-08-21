//MISTRAL-7B DATASET v1.0 Category: Sudoku solver ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#define SIZE 9
#define BLOCK_SIZE 3

typedef struct {
    int value;
    bool visited;
} cell;

void print_board(cell board[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%d ", board[i][j].value);
            if (j % BLOCK_SIZE == BLOCK_SIZE - 1) {
                printf("| ");
            }
        }
        printf("\n");
        if (i % BLOCK_SIZE == BLOCK_SIZE - 1) {
            printf("---------+----------+----------\n");
        }
    }
}

bool is_valid(cell board[SIZE][SIZE], int row, int col, int num) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        if (board[row][i].value == num || board[i][col].value == num) {
            return false;
        }
    }

    int box_row = row - row % BLOCK_SIZE;
    int box_col = col - col % BLOCK_SIZE;

    for (i = box_row; i < box_row + BLOCK_SIZE; i++) {
        for (j = box_col; j < box_col + BLOCK_SIZE; j++) {
            if (board[i][j].value == num) {
                return false;
            }
        }
    }

    return true;
}

bool solve_sudoku(cell board[SIZE][SIZE], int row, int col) {
    int num;
    if (row >= SIZE) {
        return true;
    }

    if (col >= SIZE) {
        return solve_sudoku(board, row + 1, 0);
    }

    if (board[row][col].value != 0) {
        return solve_sudoku(board, row, col + 1);
    }

    for (num = 1; num <= SIZE; num++) {
        if (is_valid(board, row, col, num)) {
            board[row][col].value = num;
            if (solve_sudoku(board, row, col + 1)) {
                return true;
            }
            board[row][col].value = 0;
        }
    }

    return false;
}

int main() {
    srand(time(NULL));
    cell board[SIZE][SIZE];

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (rand() % 2 == 0) {
                board[i][j].value = rand() % SIZE + 1;
            }
        }
    }

    printf("Initial board:\n");
    print_board(board);

    if (solve_sudoku(board, 0, 0)) {
        printf("\nSolved board:\n");
        print_board(board);
    } else {
        printf("\nNo solution found.\n");
    }

    return 0;
}