//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: beginner-friendly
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

void generate_board(int board[SIZE][SIZE]) {
    for(int i=0; i<SIZE; i++) {
        for(int j=0; j<SIZE; j++) {
            board[i][j] = 0;
        }
    }
}

int is_valid(int board[SIZE][SIZE], int row, int col, int num) {
    for(int i=0; i<SIZE; i++) {
        if(board[row][i] == num || board[i][col] == num) {
            return 0;
        }
    }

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
    int row, col;
    for(row=0; row<SIZE; row++) {
        for(col=0; col<SIZE; col++) {
            if(board[row][col] == 0) {
                for(int num=1; num<=SIZE; num++) {
                    if(is_valid(board, row, col, num)) {
                        board[row][col] = num;
                        if(solve_sudoku(board)) {
                            return 1;
                        }
                        board[row][col] = 0;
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
    generate_board(board);
    print_board(board);

    srand(time(0));
    int row, col;
    for(row=0; row<SIZE; row++) {
        for(col=0; col<SIZE; col++) {
            board[row][col] = rand() % SIZE + 1;
        }
    }

    solve_sudoku(board);
    print_board(board);

    return 0;
}