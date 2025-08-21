//GEMINI-pro DATASET v1.0 Category: Chess engine ; Style: innovative
#include <stdlib.h>
#include <stdio.h>
#include <assert.h>

typedef struct {
    int x, y;
} Point;

typedef enum {
    WHITE,
    BLACK,
    EMPTY
} Piece;

typedef struct {
    Piece piece;
    Point position;
} BoardSquare;

typedef struct {
    BoardSquare squares[8][8];
    Piece turn;
} ChessBoard;

void initBoard(ChessBoard *board) {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            board->squares[i][j].piece = EMPTY;
        }
    }

    // Place the pawns
    for (int i = 0; i < 8; i++) {
        board->squares[1][i].piece = BLACK;
        board->squares[6][i].piece = WHITE;
    }

    // Place the rooks
    board->squares[0][0].piece = BLACK;
    board->squares[0][7].piece = BLACK;
    board->squares[7][0].piece = WHITE;
    board->squares[7][7].piece = WHITE;

    // Place the knights
    board->squares[0][1].piece = BLACK;
    board->squares[0][6].piece = BLACK;
    board->squares[7][1].piece = WHITE;
    board->squares[7][6].piece = WHITE;

    // Place the bishops
    board->squares[0][2].piece = BLACK;
    board->squares[0][5].piece = BLACK;
    board->squares[7][2].piece = WHITE;
    board->squares[7][5].piece = WHITE;

    // Place the queen
    board->squares[0][3].piece = BLACK;
    board->squares[7][3].piece = WHITE;

    // Place the king
    board->squares[0][4].piece = BLACK;
    board->squares[7][4].piece = WHITE;

    board->turn = WHITE;
}

void printBoard(ChessBoard *board) {
    printf("   a b c d e f g h\n");
    for (int i = 0; i < 8; i++) {
        printf("%d ", 8 - i);
        for (int j = 0; j < 8; j++) {
            switch (board->squares[i][j].piece) {
                case EMPTY:
                    printf(" .");
                    break;
                case WHITE:
                    printf(" W");
                    break;
                case BLACK:
                    printf(" B");
                    break;
            }
        }
        printf("\n");
    }
}

int main() {
    ChessBoard board;
    initBoard(&board);
    printBoard(&board);

    return 0;
}