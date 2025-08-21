//Falcon-180B DATASET v1.0 Category: Checkers Game ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 8
#define NO_OF_PIECES 12

char board[BOARD_SIZE][BOARD_SIZE];
char pieces[NO_OF_PIECES];

void initBoard() {
    int i, j;

    for(i = 0; i < BOARD_SIZE; i++) {
        for(j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = '.';
        }
    }

    int count = 0;
    for(i = 0; i < NO_OF_PIECES; i++) {
        if(i % 2 == 0) {
            pieces[i] = 'W';
        } else {
            pieces[i] = 'B';
        }
    }
}

void drawBoard() {
    int i, j;

    for(i = 0; i < BOARD_SIZE; i++) {
        for(j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

void movePiece(int fromRow, int fromCol, int toRow, int toCol) {
    if(board[toRow][toCol] == '.') {
        board[toRow][toCol] = board[fromRow][fromCol];
        board[fromRow][fromCol] = '.';
    }
}

int main() {
    srand(time(NULL));
    initBoard();
    drawBoard();

    int player = 1;
    int turn = 0;
    int fromRow, fromCol, toRow, toCol;

    while(1) {
        drawBoard();

        if(player == 1) {
            printf("Player 1's turn.\n");
        } else {
            printf("Player 2's turn.\n");
        }

        scanf("%d %d %d %d", &fromRow, &fromCol, &toRow, &toCol);

        if(board[fromRow][fromCol] == '.' || board[fromRow][fromCol] == player) {
            movePiece(fromRow, fromCol, toRow, toCol);
            turn++;

            if(turn % 2 == 0) {
                player =!player;
            }
        } else {
            printf("Invalid move.\n");
        }
    }

    return 0;
}