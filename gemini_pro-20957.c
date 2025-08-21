//GEMINI-pro DATASET v1.0 Category: Chess AI ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum {
    WHITE,
    BLACK,
    EMPTY
};

enum {
    PAWN,
    KNIGHT,
    BISHOP,
    ROOK,
    QUEEN,
    KING
};

struct {
    int x, y;
} moves[8][8];

char board[8][8];

int main() {
    int i, j;

    // Initialize the board.
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 8; j++) {
            board[i][j] = EMPTY;
        }
    }

    // Place the pieces on the board.
    board[0][0] = board[0][7] = ROOK;
    board[0][1] = board[0][6] = KNIGHT;
    board[0][2] = board[0][5] = BISHOP;
    board[0][3] = QUEEN;
    board[0][4] = KING;

    for (i = 0; i < 8; i++) {
        board[1][i] = PAWN;
    }

    for (i = 7; i >= 2; i--) {
        for (j = 0; j < 8; j++) {
            board[i][j] = board[8 - i - 1][j];
        }
    }

    // Print the board.
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 8; j++) {
            switch (board[i][j]) {
                case WHITE:
                    printf("W ");
                    break;
                case BLACK:
                    printf("B ");
                    break;
                case EMPTY:
                    printf("  ");
                    break;
            }
        }
        printf("\n");
    }

    return 0;
}