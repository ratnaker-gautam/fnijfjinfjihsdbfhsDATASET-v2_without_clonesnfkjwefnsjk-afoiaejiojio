//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>

#define SIZE 9

int is_valid(int board[SIZE][SIZE], int row, int col, int num) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        if (board[row][i] == num)
            return 0;
    }
    for (j = 0; j < SIZE; j++) {
        if (board[i][j] == num)
            return 0;
    }
    int subrow = (row / 3) * 3;
    int subcol = (col / 3) * 3;
    for (i = subrow; i < subrow + 3; i++) {
        for (j = subcol; j < subcol + 3; j++) {
            if (board[i][j] == num)
                return 0;
        }
    }
    return 1;
}

void print_board(int board[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int main() {
    int board[SIZE][SIZE];
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j] = 0;
        }
    }
    int num;
    printf("Enter the numbers in the Sudoku board:\n");
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            scanf("%d", &num);
            if (num!= 0) {
                board[i][j] = num;
            }
        }
    }
    int row, col;
    for (row = 0; row < SIZE; row++) {
        for (col = 0; col < SIZE; col++) {
            if (board[row][col] == 0) {
                for (num = 1; num <= SIZE; num++) {
                    if (is_valid(board, row, col, num)) {
                        board[row][col] = num;
                        if (row == SIZE - 1 && col == SIZE - 1) {
                            printf("Sudoku solved:\n");
                            print_board(board);
                            return 0;
                        } else {
                            continue;
                        }
                    }
                }
                board[row][col] = 0;
            }
        }
    }
    printf("No solution found.\n");
    return 0;
}