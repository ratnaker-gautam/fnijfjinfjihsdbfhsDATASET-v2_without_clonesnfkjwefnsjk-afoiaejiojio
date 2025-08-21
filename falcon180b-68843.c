//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: Romeo and Juliet
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<limits.h>
#include<math.h>
#include<stdbool.h>
#include<string.h>
#define MAX 9

typedef struct {
    int row;
    int col;
} Position;

void printBoard(int board[MAX][MAX]) {
    int i,j;
    for(i=0;i<MAX;i++) {
        for(j=0;j<MAX;j++) {
            printf("%d ",board[i][j]);
        }
        printf("\n");
    }
}

bool isValid(int board[MAX][MAX],int row,int col,int num) {
    int i,j;
    for(i=0;i<MAX;i++) {
        if(board[row][i]==num || board[i][col]==num) {
            return false;
        }
    }
    int startRow = (row/3)*3;
    int startCol = (col/3)*3;
    for(i=startRow;i<startRow+3;i++) {
        for(j=startCol;j<startCol+3;j++) {
            if(board[i][j]==num) {
                return false;
            }
        }
    }
    return true;
}

bool solveBoard(int board[MAX][MAX]) {
    int i,j;
    for(i=0;i<MAX;i++) {
        for(j=0;j<MAX;j++) {
            if(board[i][j]==0) {
                for(int num=1;num<=MAX;num++) {
                    if(isValid(board,i,j,num)) {
                        board[i][j] = num;
                        if(solveBoard(board)) {
                            return true;
                        } else {
                            board[i][j] = 0;
                        }
                    }
                }
                return false;
            }
        }
    }
    return true;
}

int main() {
    int board[MAX][MAX];
    int i,j;
    for(i=0;i<MAX;i++) {
        for(j=0;j<MAX;j++) {
            board[i][j] = 0;
        }
    }
    srand(time(0));
    int startRow = rand()%MAX;
    int startCol = rand()%MAX;
    board[startRow][startCol] = rand()%MAX + 1;
    if(solveBoard(board)) {
        printf("Solution:\n");
        printBoard(board);
    } else {
        printf("No solution exists.\n");
    }
    return 0;
}