//GEMINI-pro DATASET v1.0 Category: Chess AI ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point pos;
    int type;
} Piece;

typedef struct {
    Piece pieces[32];
    char board[8][8];
} Board;

void initBoard(Board *board) {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            board->board[i][j] = '.';
        }
    }

    for (int i = 0; i < 8; i++) {
        board->pieces[i].type = 1;
        board->pieces[i].pos.x = 1;
        board->pieces[i].pos.y = i;

        board->pieces[i + 8].type = 2;
        board->pieces[i + 8].pos.x = 6;
        board->pieces[i + 8].pos.y = i;
    }

    board->pieces[16].type = 3;
    board->pieces[16].pos.x = 0;
    board->pieces[16].pos.y = 4;

    board->pieces[17].type = 4;
    board->pieces[17].pos.x = 7;
    board->pieces[17].pos.y = 4;

    board->pieces[18].type = 5;
    board->pieces[18].pos.x = 0;
    board->pieces[18].pos.y = 3;

    board->pieces[19].type = 5;
    board->pieces[19].pos.x = 7;
    board->pieces[19].pos.y = 3;

    board->pieces[20].type = 6;
    board->pieces[20].pos.x = 0;
    board->pieces[20].pos.y = 2;

    board->pieces[21].type = 6;
    board->pieces[21].pos.x = 7;
    board->pieces[21].pos.y = 2;

    board->pieces[22].type = 7;
    board->pieces[22].pos.x = 0;
    board->pieces[22].pos.y = 0;

    board->pieces[23].type = 7;
    board->pieces[23].pos.x = 7;
    board->pieces[23].pos.y = 0;
}

void printBoard(Board *board) {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            printf("%c ", board->board[i][j]);
        }
        printf("\n");
    }
}

int main() {
    Board board;
    initBoard(&board);
    printBoard(&board);

    return 0;
}