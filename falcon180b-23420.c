//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 9

void print_board(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

void generate_board(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board[i][j] = (char) (rand() % 9 + 1) + '0';
        }
    }
}

int is_valid(char board[SIZE][SIZE], int row, int col, int num) {
    int start_row = row - row % 3;
    int start_col = col - col % 3;

    for (int i = start_row; i < start_row + 3; i++) {
        for (int j = start_col; j < start_col + 3; j++) {
            if (board[i][j] == num + '0') {
                return 0;
            }
        }
    }

    return 1;
}

int solve_sudoku(char board[SIZE][SIZE]) {
    int row, col;
    for (row = 0; row < SIZE; row++) {
        for (col = 0; col < SIZE; col++) {
            if (board[row][col] == '0') {
                for (int num = 1; num <= 9; num++) {
                    if (is_valid(board, row, col, num)) {
                        board[row][col] = num + '0';
                        if (solve_sudoku(board)) {
                            return 1;
                        } else {
                            board[row][col] = '0';
                        }
                    }
                }
                return 0;
            }
        }
    }
    return 1;
}

int main(void) {
    srand(time(NULL));
    char board[SIZE][SIZE];
    generate_board(board);
    print_board(board);
    if (solve_sudoku(board)) {
        printf("Solution found!\n");
    } else {
        printf("No solution found.\n");
    }
    return 0;
}