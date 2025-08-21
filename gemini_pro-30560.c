//GEMINI-pro DATASET v1.0 Category: Chess engine ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    char type;
    char color;
    Position position;
} Piece;

Piece board[BOARD_SIZE][BOARD_SIZE];

void initBoard() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j].type = ' ';
            board[i][j].color = ' ';
            board[i][j].position.x = i;
            board[i][j].position.y = j;
        }
    }

    // White pieces
    board[0][0].type = 'R';
    board[0][0].color = 'w';
    board[0][1].type = 'N';
    board[0][1].color = 'w';
    board[0][2].type = 'B';
    board[0][2].color = 'w';
    board[0][3].type = 'Q';
    board[0][3].color = 'w';
    board[0][4].type = 'K';
    board[0][4].color = 'w';
    board[0][5].type = 'B';
    board[0][5].color = 'w';
    board[0][6].type = 'N';
    board[0][6].color = 'w';
    board[0][7].type = 'R';
    board[0][7].color = 'w';
    for (int i = 0; i < BOARD_SIZE; i++) {
        board[1][i].type = 'P';
        board[1][i].color = 'w';
    }

    // Black pieces
    board[7][0].type = 'r';
    board[7][0].color = 'b';
    board[7][1].type = 'n';
    board[7][1].color = 'b';
    board[7][2].type = 'b';
    board[7][2].color = 'b';
    board[7][3].type = 'q';
    board[7][3].color = 'b';
    board[7][4].type = 'k';
    board[7][4].color = 'b';
    board[7][5].type = 'b';
    board[7][5].color = 'b';
    board[7][6].type = 'n';
    board[7][6].color = 'b';
    board[7][7].type = 'r';
    board[7][7].color = 'b';
    for (int i = 0; i < BOARD_SIZE; i++) {
        board[6][i].type = 'p';
        board[6][i].color = 'b';
    }
}

void printBoard() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board[i][j].type);
        }
        printf("\n");
    }
}

int main() {
    initBoard();
    printBoard();

    return 0;
}