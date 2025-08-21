//Falcon-180B DATASET v1.0 Category: Chess engine ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 8
#define PIECE_TYPES 6
#define PIECE_NONE -1
#define PIECE_PAWN 0
#define PIECE_ROOK 1
#define PIECE_KNIGHT 2
#define PIECE_BISHOP 3
#define PIECE_QUEEN 4
#define PIECE_KING 5

typedef struct {
    int piece;
    int color;
} Piece;

Piece board[BOARD_SIZE][BOARD_SIZE];

void initBoard() {
    int i, j;
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            board[i][j].piece = PIECE_NONE;
        }
    }
}

void printBoard() {
    int i, j;
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j].piece == PIECE_NONE) {
                printf(" ");
            } else {
                printf("%c", 'A' + board[i][j].piece);
            }
        }
        printf("\n");
    }
}

void movePiece(int fromX, int fromY, int toX, int toY, int piece) {
    board[toX][toY].piece = board[fromX][fromY].piece;
    board[fromX][fromY].piece = PIECE_NONE;
}

int main() {
    srand(time(NULL));
    initBoard();

    // Place pieces randomly
    int pieceCount = 0;
    while (pieceCount < 16) {
        int x, y, piece;
        do {
            x = rand() % BOARD_SIZE;
            y = rand() % BOARD_SIZE;
            piece = rand() % PIECE_TYPES;
        } while (board[x][y].piece!= PIECE_NONE || piece == PIECE_PAWN);
        board[x][y].piece = piece;
        board[x][y].color = rand() % 2;
        pieceCount++;
    }

    printBoard();

    return 0;
}