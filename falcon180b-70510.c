//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: retro
#include <stdio.h>
#include <stdlib.h>

#define SIZE 9
#define EMPTY 0

typedef struct {
    int row;
    int col;
} Cell;

void printBoard(int board[SIZE][SIZE]) {
    for(int i=0; i<SIZE; i++) {
        for(int j=0; j<SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void fillBoard(int board[SIZE][SIZE]) {
    for(int i=0; i<SIZE; i++) {
        for(int j=0; j<SIZE; j++) {
            board[i][j] = EMPTY;
        }
    }
}

int isValid(int board[SIZE][SIZE], int row, int col, int num) {
    for(int i=0; i<SIZE; i++) {
        if(board[row][i] == num || board[i][col] == num) {
            return 0;
        }
    }
    int startRow = row - row%3;
    int startCol = col - col%3;
    for(int i=startRow; i<startRow+3; i++) {
        for(int j=startCol; j<startCol+3; j++) {
            if(board[i][j] == num) {
                return 0;
            }
        }
    }
    return 1;
}

int backtrack(int board[SIZE][SIZE], int row, int col) {
    if(col == SIZE-1) {
        row++;
        col = 0;
    }
    if(row == SIZE) {
        return 1;
    }
    if(col > SIZE-1) {
        return 0;
    }
    if(board[row][col] == EMPTY) {
        for(int i=1; i<=SIZE; i++) {
            if(isValid(board, row, col, i)) {
                board[row][col] = i;
                if(backtrack(board, row, col+1)) {
                    return 1;
                }
                board[row][col] = EMPTY;
            }
        }
        return 0;
    }
    return backtrack(board, row, col+1);
}

int main() {
    int board[SIZE][SIZE];
    fillBoard(board);
    int row, col;
    for(int i=0; i<SIZE; i++) {
        for(int j=0; j<SIZE; j++) {
            scanf("%d", &board[i][j]);
        }
    }
    int result = backtrack(board, 0, 0);
    if(result) {
        printBoard(board);
    } else {
        printf("Invalid Sudoku\n");
    }
    return 0;
}