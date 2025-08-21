//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: artistic
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

#define SIZE 9

void drawBoard(int board[SIZE][SIZE]) {
    int i, j;
    for(i=0; i<SIZE; i++) {
        for(j=0; j<SIZE; j++) {
            if(board[i][j] == 0)
                printf("_ ");
            else
                printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

int isValid(int board[SIZE][SIZE], int row, int col, int num) {
    int i, j;

    // Check row
    for(i=0; i<SIZE; i++) {
        if(board[row][i] == num)
            return 0;
    }

    // Check column
    for(i=0; i<SIZE; i++) {
        if(board[i][col] == num)
            return 0;
    }

    // Check 3x3 box
    int startRow = (row/3)*3;
    int startCol = (col/3)*3;
    for(i=startRow; i<startRow+3; i++) {
        for(j=startCol; j<startCol+3; j++) {
            if(board[i][j] == num)
                return 0;
        }
    }

    return 1;
}

void fillBoard(int board[SIZE][SIZE]) {
    int i, j;
    for(i=0; i<SIZE; i++) {
        for(j=0; j<SIZE; j++) {
            board[i][j] = 0;
        }
    }
}

int main() {
    srand(time(0));
    int board[SIZE][SIZE];
    fillBoard(board);

    int i, j;
    for(i=0; i<SIZE; i++) {
        for(j=0; j<SIZE; j++) {
            board[i][j] = rand() % 9 + 1;
        }
    }

    drawBoard(board);

    int row, col;
    while(1) {
        printf("\nEnter the row and column of the cell you want to fill: ");
        scanf("%d %d", &row, &col);
        if(row >= 0 && row < SIZE && col >= 0 && col < SIZE) {
            if(board[row][col] == 0) {
                int num;
                while(1) {
                    printf("\nEnter a number between 1 and 9: ");
                    scanf("%d", &num);
                    if(isValid(board, row, col, num)) {
                        board[row][col] = num;
                        drawBoard(board);
                        break;
                    }
                }
            }
        }
    }

    return 0;
}