//GEMINI-pro DATASET v1.0 Category: Chess AI ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int row;
    int col;
} Position;

typedef struct {
    enum {
        PAWN,
        ROOK,
        BISHOP,
        KNIGHT,
        QUEEN,
        KING,
    } type;
    enum {
        WHITE,
        BLACK,
    } color;
    Position pos;
} Piece;

typedef struct {
    Piece chessboard[8][8];
} Board;

void init_board(Board *board) {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            board->chessboard[i][j].type = 0;
            board->chessboard[i][j].color = 0;
            board->chessboard[i][j].pos.row = i;
            board->chessboard[i][j].pos.col = j;
        }
    }

    // Place white pawns
    for (int i = 0; i < 8; i++) {
        board->chessboard[1][i].type = PAWN;
        board->chessboard[1][i].color = WHITE;
    }

    // Place black pawns
    for (int i = 0; i < 8; i++) {
        board->chessboard[6][i].type = PAWN;
        board->chessboard[6][i].color = BLACK;
    }

    // Place white rooks
    board->chessboard[0][0].type = ROOK;
    board->chessboard[0][0].color = WHITE;
    board->chessboard[0][7].type = ROOK;
    board->chessboard[0][7].color = WHITE;

    // Place black rooks
    board->chessboard[7][0].type = ROOK;
    board->chessboard[7][0].color = BLACK;
    board->chessboard[7][7].type = ROOK;
    board->chessboard[7][7].color = BLACK;

    // Place white knights
    board->chessboard[0][1].type = KNIGHT;
    board->chessboard[0][1].color = WHITE;
    board->chessboard[0][6].type = KNIGHT;
    board->chessboard[0][6].color = WHITE;

    // Place black knights
    board->chessboard[7][1].type = KNIGHT;
    board->chessboard[7][1].color = BLACK;
    board->chessboard[7][6].type = KNIGHT;
    board->chessboard[7][6].color = BLACK;

    // Place white bishops
    board->chessboard[0][2].type = BISHOP;
    board->chessboard[0][2].color = WHITE;
    board->chessboard[0][5].type = BISHOP;
    board->chessboard[0][5].color = WHITE;

    // Place black bishops
    board->chessboard[7][2].type = BISHOP;
    board->chessboard[7][2].color = BLACK;
    board->chessboard[7][5].type = BISHOP;
    board->chessboard[7][5].color = BLACK;

    // Place white queen
    board->chessboard[0][3].type = QUEEN;
    board->chessboard[0][3].color = WHITE;

    // Place black queen
    board->chessboard[7][3].type = QUEEN;
    board->chessboard[7][3].color = BLACK;

    // Place white king
    board->chessboard[0][4].type = KING;
    board->chessboard[0][4].color = WHITE;

    // Place black king
    board->chessboard[7][4].type = KING;
    board->chessboard[7][4].color = BLACK;
}

void print_board(Board *board) {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            switch (board->chessboard[i][j].type) {
                case PAWN:
                    printf("P");
                    break;
                case ROOK:
                    printf("R");
                    break;
                case BISHOP:
                    printf("B");
                    break;
                case KNIGHT:
                    printf("N");
                    break;
                case QUEEN:
                    printf("Q");
                    break;
                case KING:
                    printf("K");
                    break;
                default:
                    printf(".");
                    break;
            }
        }
        printf("\n");
    }
}

int main() {
    Board board;

    init_board(&board);
    print_board(&board);

    return 0;
}