//Falcon-180B DATASET v1.0 Category: Chess engine ; Style: happy
#include <stdio.h>
#include <stdlib.h>

#define SIZE 8
#define WHITE 1
#define BLACK -1
#define EMPTY 0

int board[SIZE][SIZE];
int turn;

void initBoard() {
    int i, j;

    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            board[i][j] = EMPTY;
        }
    }

    turn = WHITE;
}

void drawBoard() {
    int i, j;

    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            if(board[i][j] == WHITE) {
                printf("W ");
            } else if(board[i][j] == BLACK) {
                printf("B ");
            } else {
                printf("- ");
            }
        }
        printf("\n");
    }
}

void movePiece(int fromX, int fromY, int toX, int toY) {
    if(board[toX][toY] == EMPTY) {
        board[toX][toY] = board[fromX][fromY];
        board[fromX][fromY] = EMPTY;
    } else {
        printf("Invalid move!\n");
    }
}

int checkWin() {
    int i, j;
    int count = 0;

    // Check diagonals
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            if(board[i][j]!= EMPTY) {
                count++;
            }
        }
    }

    if(count == SIZE) {
        return 1;
    }

    count = 0;

    // Check rows and columns
    for(i = 0; i < SIZE; i++) {
        for(j = 0; j < SIZE; j++) {
            if(board[i][j]!= EMPTY) {
                count++;
            }
        }
    }

    if(count == SIZE) {
        return 1;
    }

    return 0;
}

int main() {
    int i, j;

    initBoard();

    while(1) {
        drawBoard();

        printf("Enter your move: ");
        scanf("%d %d", &i, &j);

        if(board[i-1][j-1] == EMPTY) {
            movePiece(i-1, j-1, i-1, j-1);
            if(checkWin()) {
                printf("Player %d wins!\n", turn);
                break;
            } else if(turn == WHITE) {
                turn = BLACK;
            } else {
                turn = WHITE;
            }
        } else {
            printf("Invalid move!\n");
        }
    }

    return 0;
}