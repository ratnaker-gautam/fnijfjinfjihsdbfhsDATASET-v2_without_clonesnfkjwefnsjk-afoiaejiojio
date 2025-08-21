//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 9

int board[SIZE][SIZE] = {0};
void printBoard(int board[SIZE][SIZE]) {
    for(int i=0;i<SIZE;i++) {
        for(int j=0;j<SIZE;j++) {
            printf("%d ",board[i][j]);
        }
        printf("\n");
    }
}

void setBoard() {
    for(int i=0;i<SIZE;i++) {
        for(int j=0;j<SIZE;j++) {
            board[i][j] = rand()%9+1;
        }
    }
}

int isValid(int x,int y) {
    int row = (x/3)*3;
    int col = (y/3)*3;
    for(int i=0;i<3;i++) {
        for(int j=0;j<3;j++) {
            if(board[row+i][col+j] == board[x][y]) {
                return 0;
            }
        }
    }
    return 1;
}

void solveBoard() {
    int x = rand()%SIZE;
    int y = rand()%SIZE;
    while(!isValid(x,y)) {
        x = rand()%SIZE;
        y = rand()%SIZE;
    }
    board[x][y] = rand()%9+1;
    for(int i=0;i<SIZE;i++) {
        for(int j=0;j<SIZE;j++) {
            if(board[i][j] == 0) {
                int count = 0;
                for(int k=0;k<3;k++) {
                    if(isValid(i,j+k*3)) {
                        count++;
                    }
                }
                if(count == 0) {
                    board[i][j] = rand()%9+1;
                }
            }
        }
    }
    printBoard(board);
}

int main() {
    srand(time(NULL));
    setBoard();
    solveBoard();
    return 0;
}