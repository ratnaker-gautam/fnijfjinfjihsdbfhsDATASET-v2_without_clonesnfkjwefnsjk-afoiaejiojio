//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 9

typedef struct {
    int row;
    int col;
} Cell;

void printBoard(int board[SIZE][SIZE]) {
    int i, j;
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int isValid(int board[SIZE][SIZE], int value, int row, int col) {
    int i, j;
    for(i = 0; i < SIZE; i++) {
        if(board[row][i] == value) {
            return 0;
        }
    }
    for(i = 0; i < SIZE; i++) {
        if(board[i][col] == value) {
            return 0;
        }
    }
    int boxRow = row - row % 3;
    int boxCol = col - col % 3;
    for(i = boxRow; i < boxRow + 3; i++) {
        for(j = boxCol; j < boxCol + 3; j++) {
            if(board[i][j] == value) {
                return 0;
            }
        }
    }
    return 1;
}

void solveBoard(int board[SIZE][SIZE]) {
    int i, j;
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            if(board[i][j] == 0) {
                int value = 1;
                while(!isValid(board, value, i, j)) {
                    value++;
                }
                board[i][j] = value;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    int board[SIZE][SIZE];
    int i, j;
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            board[i][j] = 0;
        }
    }
    int startRow = rand() % SIZE;
    int startCol = rand() % SIZE;
    board[startRow][startCol] = 1;
    solveBoard(board);
    printBoard(board);
    return 0;
}