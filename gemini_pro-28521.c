//GEMINI-pro DATASET v1.0 Category: Chess engine ; Style: portable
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
} Piece;

typedef struct {
    Piece board[BOARD_SIZE][BOARD_SIZE];
} Board;

Board board;

void initBoard() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board.board[i][j].type = ' ';
            board.board[i][j].color = ' ';
        }
    }

    // Place the pawns
    for (int i = 0; i < BOARD_SIZE; i++) {
        board.board[1][i].type = 'P';
        board.board[1][i].color = 'b';
        board.board[6][i].type = 'P';
        board.board[6][i].color = 'w';
    }

    // Place the rooks
    board.board[0][0].type = 'R';
    board.board[0][0].color = 'b';
    board.board[0][7].type = 'R';
    board.board[0][7].color = 'b';
    board.board[7][0].type = 'R';
    board.board[7][0].color = 'w';
    board.board[7][7].type = 'R';
    board.board[7][7].color = 'w';

    // Place the knights
    board.board[0][1].type = 'N';
    board.board[0][1].color = 'b';
    board.board[0][6].type = 'N';
    board.board[0][6].color = 'b';
    board.board[7][1].type = 'N';
    board.board[7][1].color = 'w';
    board.board[7][6].type = 'N';
    board.board[7][6].color = 'w';

    // Place the bishops
    board.board[0][2].type = 'B';
    board.board[0][2].color = 'b';
    board.board[0][5].type = 'B';
    board.board[0][5].color = 'b';
    board.board[7][2].type = 'B';
    board.board[7][2].color = 'w';
    board.board[7][5].type = 'B';
    board.board[7][5].color = 'w';

    // Place the queen
    board.board[0][3].type = 'Q';
    board.board[0][3].color = 'b';
    board.board[7][3].type = 'Q';
    board.board[7][3].color = 'w';

    // Place the king
    board.board[0][4].type = 'K';
    board.board[0][4].color = 'b';
    board.board[7][4].type = 'K';
    board.board[7][4].color = 'w';
}

// Print the board to the console
void printBoard() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c", board.board[i][j].type);
        }
        printf("\n");
    }
}

int main() {
    initBoard();
    printBoard();

    return 0;
}