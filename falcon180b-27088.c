//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define SIZE 9

void print_board(int board[][SIZE]) {
    int i, j;
    for(i=0; i<SIZE; i++) {
        for(j=0; j<SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int is_valid(int board[][SIZE], int row, int col, int num) {
    int i, j;
    for(i=0; i<SIZE; i++) {
        if(board[row][i] == num || board[i][col] == num) {
            return false;
        }
    }
    int box_row = row - row%3;
    int box_col = col - col%3;
    for(i=box_row; i<box_row+3; i++) {
        for(j=box_col; j<box_col+3; j++) {
            if(board[i][j] == num) {
                return false;
            }
        }
    }
    return true;
}

int main() {
    srand(time(NULL));
    int board[SIZE][SIZE];
    int i, j;
    for(i=0; i<SIZE; i++) {
        for(j=0; j<SIZE; j++) {
            board[i][j] = rand()%9 + 1;
        }
    }
    print_board(board);
    int num, row, col;
    while(true) {
        printf("Enter a number to fill in the board (0 to exit): ");
        scanf("%d", &num);
        if(num == 0) {
            break;
        }
        row = rand()%SIZE;
        col = rand()%SIZE;
        while(!is_valid(board, row, col, num)) {
            row = rand()%SIZE;
            col = rand()%SIZE;
        }
        board[row][col] = num;
        print_board(board);
    }
    return 0;
}