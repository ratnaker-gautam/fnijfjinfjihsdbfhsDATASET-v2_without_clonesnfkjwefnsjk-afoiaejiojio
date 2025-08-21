//GEMINI-pro DATASET v1.0 Category: Chess engine ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Romeo and Juliet style!

typedef struct {
    int x, y;
} point;

typedef struct {
    point pos;
    int color;
    int type;
} piece;

char board[8][8];
piece pieces[32];

void draw_board() {
    printf("  a b c d e f g h\n");
    printf(" +---+---+---+---+---+---+---+---+\n");
    for (int y = 0; y < 8; y++) {
        printf("%d|", 8 - y);
        for (int x = 0; x < 8; x++) {
            printf(" %c |", board[y][x]);
        }
        printf("\n +---+---+---+---+---+---+---+---+\n");
    }
}

int init_pieces() {
    // Set up the pieces
    pieces[0] = (piece) { { 0, 0 }, -1, 1 }; // Black rook
    pieces[1] = (piece) { { 1, 0 }, -1, 1 }; // Black knight
    pieces[2] = (piece) { { 2, 0 }, -1, 3 }; // Black bishop
    pieces[3] = (piece) { { 3, 0 }, -1, 4 }; // Black queen
    pieces[4] = (piece) { { 4, 0 }, -1, 5 }; // Black king
    pieces[5] = (piece) { { 5, 0 }, -1, 3 }; // Black bishop
    pieces[6] = (piece) { { 6, 0 }, -1, 1 }; // Black knight
    pieces[7] = (piece) { { 7, 0 }, -1, 1 }; // Black rook
    for (int i = 8; i < 16; i++) {
        pieces[i] = (piece) { { i - 8, 1 }, -1, 2 }; // Black pawn
    }
    pieces[16] = (piece) { { 0, 7 }, 1, 1 }; // White rook
    pieces[17] = (piece) { { 1, 7 }, 1, 1 }; // White knight
    pieces[18] = (piece) { { 2, 7 }, 1, 3 }; // White bishop
    pieces[19] = (piece) { { 3, 7 }, 1, 4 }; // White queen
    pieces[20] = (piece) { { 4, 7 }, 1, 5 }; // White king
    pieces[21] = (piece) { { 5, 7 }, 1, 3 }; // White bishop
    pieces[22] = (piece) { { 6, 7 }, 1, 1 }; // White knight
    pieces[23] = (piece) { { 7, 7 }, 1, 1 }; // White rook
    for (int i = 24; i < 32; i++) {
        pieces[i] = (piece) { { i - 24, 6 }, 1, 2 }; // White pawn
    }
    return 0;
}

int main() {
    init_pieces();
    draw_board();
    return 0;
}