//Falcon-180B DATASET v1.0 Category: Terminal Based Game ; Style: peaceful
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#define SIZE 10

typedef struct {
    int x;
    int y;
} Cell;

void drawBoard(Cell board[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (board[i][j].x == 0 && board[i][j].y == 0)
                printf("  ");
            else if (board[i][j].x == 1 && board[i][j].y == 0)
                printf("|_");
            else if (board[i][j].x == 0 && board[i][j].y == 1)
                printf("| ");
            else if (board[i][j].x == 1 && board[i][j].y == 1)
                printf("|_");
        }
        printf("\n");
    }
}

void initializeBoard(Cell board[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j].x = 0;
            board[i][j].y = 0;
        }
    }
}

void gameBoard(Cell board[SIZE][SIZE]) {
    int i, j;
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (board[i][j].x == 1 && board[i][j].y == 0) {
                board[i][j].x = 1;
                board[i][j].y = 1;
            }
            else if (board[i][j].x == 1 && board[i][j].y == 1) {
                board[i][j].x = 0;
                board[i][j].y = 0;
            }
        }
    }
}

int main() {
    Cell board[SIZE][SIZE];
    initializeBoard(board);
    drawBoard(board);
    gameBoard(board);
    drawBoard(board);
    return 0;
}