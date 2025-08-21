//GEMINI-pro DATASET v1.0 Category: Chess engine ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8
#define BOARD_SQUARES 64
#define PIECE_EMPTY 0
#define PIECE_PAWN 1
#define PIECE_KNIGHT 2
#define PIECE_BISHOP 3
#define PIECE_ROOK 4
#define PIECE_QUEEN 5
#define PIECE_KING 6
#define COLOR_WHITE 0
#define COLOR_BLACK 1

typedef struct {
    int piece;
    int color;
} square;

typedef struct {
    square board[BOARD_SQUARES];
    int active_color;
} board;

void init_board(board *b) {
    memset(b->board, PIECE_EMPTY, sizeof(b->board));

    // White pieces
    b->board[0] = (square){PIECE_ROOK, COLOR_WHITE};
    b->board[1] = (square){PIECE_KNIGHT, COLOR_WHITE};
    b->board[2] = (square){PIECE_BISHOP, COLOR_WHITE};
    b->board[3] = (square){PIECE_QUEEN, COLOR_WHITE};
    b->board[4] = (square){PIECE_KING, COLOR_WHITE};
    b->board[5] = (square){PIECE_BISHOP, COLOR_WHITE};
    b->board[6] = (square){PIECE_KNIGHT, COLOR_WHITE};
    b->board[7] = (square){PIECE_ROOK, COLOR_WHITE};
    for (int i = 0; i < BOARD_SIZE; i++) {
        b->board[i + 8] = (square){PIECE_PAWN, COLOR_WHITE};
    }

    // Black pieces
    b->board[56] = (square){PIECE_ROOK, COLOR_BLACK};
    b->board[57] = (square){PIECE_KNIGHT, COLOR_BLACK};
    b->board[58] = (square){PIECE_BISHOP, COLOR_BLACK};
    b->board[59] = (square){PIECE_QUEEN, COLOR_BLACK};
    b->board[60] = (square){PIECE_KING, COLOR_BLACK};
    b->board[61] = (square){PIECE_BISHOP, COLOR_BLACK};
    b->board[62] = (square){PIECE_KNIGHT, COLOR_BLACK};
    b->board[63] = (square){PIECE_ROOK, COLOR_BLACK};
    for (int i = 0; i < BOARD_SIZE; i++) {
        b->board[i + 48] = (square){PIECE_PAWN, COLOR_BLACK};
    }

    b->active_color = COLOR_WHITE;
}

void print_board(board *b) {
    for (int rank = 0; rank < BOARD_SIZE; rank++) {
        for (int file = 0; file < BOARD_SIZE; file++) {
            square s = b->board[rank * BOARD_SIZE + file];
            char c = ' ';
            switch (s.piece) {
                case PIECE_EMPTY:
                    c = ' ';
                    break;
                case PIECE_PAWN:
                    c = 'P';
                    break;
                case PIECE_KNIGHT:
                    c = 'N';
                    break;
                case PIECE_BISHOP:
                    c = 'B';
                    break;
                case PIECE_ROOK:
                    c = 'R';
                    break;
                case PIECE_QUEEN:
                    c = 'Q';
                    break;
                case PIECE_KING:
                    c = 'K';
                    break;
            }
            if (s.color == COLOR_WHITE) {
                c += 32;
            }
            printf("%c ", c);
        }
        printf("\n");
    }
}

int main() {
    board b;
    init_board(&b);
    print_board(&b);
    return 0;
}