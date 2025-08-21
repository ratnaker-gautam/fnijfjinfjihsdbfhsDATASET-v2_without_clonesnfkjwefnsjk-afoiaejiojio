//MISTRAL-7B DATASET v1.0 Category: Sudoku solver ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define SIZE 9

void print_board(int board[SIZE][SIZE]) {
    int i, j;
    printf("\n**************************\n");
    for (i = 0; i < SIZE; i++) {
        printf("|");
        for (j = 0; j < SIZE; j++) {
            printf("%d ", board[i][j]);
            if (j < SIZE - 1)
                printf("|");
        }
        printf("\n");
        if (i < SIZE - 1)
            printf("---------------------\n");
    }
    printf("\n**************************\n");
}

bool is_valid(int board[SIZE][SIZE], int row, int col, int num) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        if (board[row][i] == num || board[i][col] == num)
            return false;
    }

    int box_row = row - row % 3, box_col = col - col % 3;
    for (i = box_row; i < box_row + 3; i++) {
        for (j = box_col; j < box_col + 3; j++) {
            if (board[i][j] == num)
                return false;
        }
    }

    return true;
}

bool solve_sudoku(int board[SIZE][SIZE], int row, int col) {
    if (row > SIZE || col > SIZE)
        return true;

    if (board[row][col] != 0)
        return solve_sudoku(board, row, col + 1);

    for (int num = 1; num <= SIZE; num++) {
        if (is_valid(board, row, col, num)) {
            board[row][col] = num;
            if (solve_sudoku(board, row, col + 1))
                return true;
            board[row][col] = 0;
        }
    }

    return false;
}

int main() {
    srand(time(NULL));

    int board[SIZE][SIZE] = {0};
    int row = 0, col = 0;

    if (SIZE * SIZE != rand() % (SIZE * SIZE + 1)) {
        printf("Generating a random board...\n");
        while (row < SIZE) {
            col = rand() % SIZE;
            if (board[row][col] == 0) {
                board[row][col] = rand() % (SIZE + 1);
                row++;
            }
        }
    } else {
        printf("Solving a given board...\n");
        print_board(board);
    }

    printf("Before solving:\n");
    print_board(board);

    if (solve_sudoku(board, 0, 0)) {
        printf("After solving:\n");
        print_board(board);
    } else {
        printf("Could not solve the board!\n");
    }

    return 0;
}