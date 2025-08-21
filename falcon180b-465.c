//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 9
#define EMPTY 0
#define NUM_VALUES 10

void print_board(int board[SIZE][SIZE]) {
    int i, j;
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int check_row(int board[SIZE][SIZE], int row, int value) {
    int i;
    for(i = 0; i < SIZE; i++) {
        if(board[row][i] == value) {
            return 0;
        }
    }
    return 1;
}

int check_col(int board[SIZE][SIZE], int col, int value) {
    int i;
    for(i = 0; i < SIZE; i++) {
        if(board[i][col] == value) {
            return 0;
        }
    }
    return 1;
}

int check_box(int board[SIZE][SIZE], int box_row, int box_col, int value) {
    int i, j;
    int start_row = box_row * 3;
    int start_col = box_col * 3;
    for(i = start_row; i < start_row + 3; i++) {
        for(j = start_col; j < start_col + 3; j++) {
            if(board[i][j] == value) {
                return 0;
            }
        }
    }
    return 1;
}

int is_valid(int board[SIZE][SIZE], int row, int col, int value) {
    return check_row(board, row, value) && check_col(board, col, value) && check_box(board, row - row % 3, col - col % 3, value);
}

int solve_sudoku(int board[SIZE][SIZE]) {
    int i, j, value;
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            if(board[i][j] == EMPTY) {
                for(value = 1; value <= NUM_VALUES; value++) {
                    if(is_valid(board, i, j, value)) {
                        board[i][j] = value;
                        if(solve_sudoku(board)) {
                            return 1;
                        }
                        board[i][j] = EMPTY;
                    }
                }
                return 0;
            }
        }
    }
    return 1;
}

int main() {
    int board[SIZE][SIZE];
    int i, j;
    srand(time(NULL));
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            board[i][j] = rand() % NUM_VALUES + 1;
        }
    }
    print_board(board);
    solve_sudoku(board);
    print_board(board);
    return 0;
}