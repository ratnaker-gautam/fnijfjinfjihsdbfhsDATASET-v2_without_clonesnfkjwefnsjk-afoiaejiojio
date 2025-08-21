//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_SIZE 9
#define MAX_ITER 100000

void print_board(int board[MAX_SIZE][MAX_SIZE]) {
    for(int i=0; i<MAX_SIZE; i++) {
        for(int j=0; j<MAX_SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int is_valid(int board[MAX_SIZE][MAX_SIZE], int row, int col, int num) {
    for(int i=0; i<MAX_SIZE; i++) {
        if(board[row][i] == num) return 0;
        if(board[i][col] == num) return 0;
    }
    int box_row = row - row%3;
    int box_col = col - col%3;
    for(int i=box_row; i<box_row+3; i++) {
        for(int j=box_col; j<box_col+3; j++) {
            if(board[i][j] == num) return 0;
        }
    }
    return 1;
}

int solve_board(int board[MAX_SIZE][MAX_SIZE]) {
    int row, col, num;
    for(int i=0; i<MAX_SIZE; i++) {
        for(int j=0; j<MAX_SIZE; j++) {
            if(board[i][j] == 0) {
                for(num=1; num<=MAX_SIZE; num++) {
                    if(is_valid(board, i, j, num)) {
                        board[i][j] = num;
                        if(solve_board(board)) return 1;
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
    srand(time(NULL));
    int board[MAX_SIZE][MAX_SIZE];
    for(int i=0; i<MAX_SIZE; i++) {
        for(int j=0; j<MAX_SIZE; j++) {
            board[i][j] = rand()%MAX_SIZE + 1;
        }
    }
    int res = solve_board(board);
    if(res) {
        printf("Solution:\n");
        print_board(board);
    } else {
        printf("No solution found!\n");
    }
    return 0;
}