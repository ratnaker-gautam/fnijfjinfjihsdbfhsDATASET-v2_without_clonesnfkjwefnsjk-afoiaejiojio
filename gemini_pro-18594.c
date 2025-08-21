//GEMINI-pro DATASET v1.0 Category: Chess AI ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8
#define PIECES_COUNT 16
#define PAWN 'p'
#define KNIGHT 'n'
#define BISHOP 'b'
#define ROOK 'r'
#define QUEEN 'q'
#define KING 'k'

typedef struct {
    char piece;
    int color;
    int x;
    int y;
} piece;

typedef struct {
    piece pieces[PIECES_COUNT];
    char board[BOARD_SIZE][BOARD_SIZE];
} board;

void print_board(board *b) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c", b->board[i][j]);
        }
        printf("\n");
    }
}

int main() {
    board b;
    memset(b.board, '.', sizeof(b.board));

    // Initialize the pieces
    for (int i = 0; i < PIECES_COUNT; i++) {
        b.pieces[i].piece = "pnbrqk"[i % 6];
        b.pieces[i].color = i < 8 ? 1 : -1;
        b.pieces[i].x = i % 8;
        b.pieces[i].y = i / 8;

        b.board[b.pieces[i].y][b.pieces[i].x] = b.pieces[i].piece;
    }

    // Print the board
    print_board(&b);

    return 0;
}