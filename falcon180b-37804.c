//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: irregular
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#define SIZE 9

void initBoard(int board[SIZE][SIZE]) {
    int i,j;
    for(i=0;i<SIZE;i++) {
        for(j=0;j<SIZE;j++) {
            board[i][j] = 0;
        }
    }
}

void printBoard(int board[SIZE][SIZE]) {
    int i,j;
    for(i=0;i<SIZE;i++) {
        for(j=0;j<SIZE;j++) {
            printf("%d ",board[i][j]);
        }
        printf("\n");
    }
}

int isValid(int board[SIZE][SIZE], int row, int col, int num) {
    int i,j;
    for(i=0;i<SIZE;i++) {
        if(board[row][i] == num || board[i][col] == num) {
            return 0;
        }
    }
    int startRow = (row/3)*3;
    int startCol = (col/3)*3;
    for(i=startRow;i<startRow+3;i++) {
        for(j=startCol;j<startCol+3;j++) {
            if(board[i][j] == num) {
                return 0;
            }
        }
    }
    return 1;
}

void solveBoard(int board[SIZE][SIZE]) {
    int i,j;
    for(i=0;i<SIZE;i++) {
        for(j=0;j<SIZE;j++) {
            if(board[i][j] == 0) {
                int num = 1;
                while(num <= SIZE) {
                    if(isValid(board,i,j,num)) {
                        board[i][j] = num;
                        if(j == SIZE-1) {
                            j = 0;
                            i++;
                        } else {
                            j++;
                        }
                    } else {
                        num++;
                    }
                }
            }
        }
    }
}

int main() {
    int board[SIZE][SIZE];
    initBoard(board);
    int i,j;
    for(i=0;i<SIZE;i++) {
        for(j=0;j<SIZE;j++) {
            scanf("%d",&board[i][j]);
        }
    }
    solveBoard(board);
    printBoard(board);
    return 0;
}