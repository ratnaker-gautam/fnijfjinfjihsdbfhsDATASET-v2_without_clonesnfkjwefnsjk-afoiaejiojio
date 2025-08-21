//Falcon-180B DATASET v1.0 Category: Chess engine ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define BOARD_SIZE 8
#define PIECE_NONE 0
#define PIECE_WHITE 1
#define PIECE_BLACK 2
#define PIECE_KING 3

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point pos;
    int type;
} Piece;

Piece board[BOARD_SIZE][BOARD_SIZE];

void initBoard() {
    int i, j;
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            board[i][j].pos.x = i;
            board[i][j].pos.y = j;
            board[i][j].type = PIECE_NONE;
        }
    }
}

void printBoard() {
    int i, j;
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            printf("%d ", board[i][j].type);
        }
        printf("\n");
    }
}

bool isValidMove(Point from, Point to) {
    int dx = to.x - from.x;
    int dy = to.y - from.y;

    if (dx == 0 && dy == 0)
        return false;

    if (dx == 0 && dy > 0)
        return true;

    if (dx == 0 && dy < 0)
        return false;

    if (dx > 0 && dy == 0)
        return true;

    if (dx > 0 && dy > 0)
        return false;

    if (dx > 0 && dy < 0)
        return true;

    if (dx < 0 && dy == 0)
        return false;

    if (dx < 0 && dy > 0)
        return true;

    if (dx < 0 && dy < 0)
        return false;

    return false;
}

void movePiece(Piece* piece, Point to) {
    piece->pos.x = to.x;
    piece->pos.y = to.y;
}

int main() {
    srand(time(NULL));

    initBoard();

    int i, j;
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            board[i][j].type = PIECE_WHITE;
        }
    }

    printBoard();

    return 0;
}