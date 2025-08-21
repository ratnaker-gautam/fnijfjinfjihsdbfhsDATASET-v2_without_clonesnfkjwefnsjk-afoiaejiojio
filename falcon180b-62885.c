//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: artistic
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#define SIZE 10
#define TRUE 1
#define FALSE 0

void createBoard(int board[SIZE][SIZE]) {
    int i,j;
    for(i=0;i<SIZE;i++) {
        for(j=0;j<SIZE;j++) {
            board[i][j] = FALSE;
        }
    }
}

void printBoard(int board[SIZE][SIZE]) {
    int i,j;
    for(i=0;i<SIZE;i++) {
        for(j=0;j<SIZE;j++) {
            if(board[i][j] == TRUE) {
                printf("* ");
            }
            else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

void addWater(int board[SIZE][SIZE],int x,int y) {
    if(x<0 || y<0 || x>=SIZE || y>=SIZE) {
        return;
    }
    if(board[x][y] == FALSE) {
        board[x][y] = TRUE;
        if(x>0 && board[x-1][y] == FALSE) {
            addWater(board,x-1,y);
        }
        if(x<SIZE-1 && board[x+1][y] == FALSE) {
            addWater(board,x+1,y);
        }
        if(y>0 && board[x][y-1] == FALSE) {
            addWater(board,x,y-1);
        }
        if(y<SIZE-1 && board[x][y+1] == FALSE) {
            addWater(board,x,y+1);
        }
    }
}

int main() {
    int board[SIZE][SIZE];
    srand(time(NULL));
    createBoard(board);
    addWater(board,0,0);
    printBoard(board);
    return 0;
}