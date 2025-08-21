//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 9

void print_board(int board[SIZE][SIZE]) {
    for(int i=0; i<SIZE; i++) {
        for(int j=0; j<SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int is_valid(int board[SIZE][SIZE], int row, int col, int num) {
    int start_row = (row/3)*3;
    int start_col = (col/3)*3;

    for(int i=start_row; i<start_row+3; i++) {
        for(int j=start_col; j<start_col+3; j++) {
            if(board[i][j] == num) {
                return 0;
            }
        }
    }

    return 1;
}

int solve_sudoku(int board[SIZE][SIZE]) {
    int count = 0;

    for(int i=0; i<SIZE; i++) {
        for(int j=0; j<SIZE; j++) {
            if(board[i][j] == 0) {
                for(int num=1; num<=9; num++) {
                    if(is_valid(board, i, j, num)) {
                        board[i][j] = num;

                        if(solve_sudoku(board)) {
                            return 1;
                        }

                        board[i][j] = 0;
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

    srand(time(NULL));

    for(int i=0; i<SIZE; i++) {
        for(int j=0; j<SIZE; j++) {
            board[i][j] = rand() % 10;
        }
    }

    printf("Before:\n");
    print_board(board);

    if(solve_sudoku(board)) {
        printf("After:\n");
        print_board(board);
    } else {
        printf("No solution found.\n");
    }

    return 0;
}