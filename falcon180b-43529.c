//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 9

void createBoard(int board[][MAX]) {
    int i, j;
    for(i=0; i<MAX; i++) {
        for(j=0; j<MAX; j++) {
            board[i][j] = 0;
        }
    }
}

void printBoard(int board[][MAX]) {
    int i, j;
    for(i=0; i<MAX; i++) {
        for(j=0; j<MAX; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int checkRow(int board[][MAX], int row) {
    int i, j=0;
    for(i=0; i<MAX; i++) {
        if(board[row][i] == 0) {
            return 0;
        }
        if(board[row][i]!= j) {
            return 0;
        }
        j++;
    }
    return 1;
}

int checkCol(int board[][MAX], int col) {
    int i, j=0;
    for(i=0; i<MAX; i++) {
        if(board[i][col] == 0) {
            return 0;
        }
        if(board[i][col]!= j) {
            return 0;
        }
        j++;
    }
    return 1;
}

int checkBox(int board[][MAX], int row, int col) {
    int i, j=0;
    for(i=0; i<3; i++) {
        for(j=0; j<3; j++) {
            if(board[i*3+row][j*3+col] == 0) {
                return 0;
            }
            if(board[i*3+row][j*3+col]!= j) {
                return 0;
            }
            j++;
        }
    }
    return 1;
}

int solveBoard(int board[][MAX]) {
    int i, j;
    for(i=0; i<MAX; i++) {
        for(j=0; j<MAX; j++) {
            if(board[i][j] == 0) {
                for(int k=1; k<=MAX; k++) {
                    if(checkRow(board, i) && checkCol(board, j) && checkBox(board, i/3, j/3)) {
                        board[i][j] = k;
                        if(solveBoard(board)) {
                            return 1;
                        } else {
                            board[i][j] = 0;
                        }
                    }
                }
                return 0;
            }
        }
    }
    return 1;
}

int main() {
    int board[MAX][MAX];
    int i, j;
    srand(time(NULL));
    for(i=0; i<MAX; i++) {
        for(j=0; j<MAX; j++) {
            board[i][j] = rand() % MAX;
        }
    }
    createBoard(board);
    printf("Unsolved Board:\n");
    printBoard(board);
    solveBoard(board);
    printf("\nSolved Board:\n");
    printBoard(board);
    return 0;
}