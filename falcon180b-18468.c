//Falcon-180B DATASET v1.0 Category: Chess AI ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 8
#define NUM_PIECES 16

enum PieceColor {
    WHITE,
    BLACK
};

enum PieceType {
    PAWN,
    ROOK,
    KNIGHT,
    BISHOP,
    QUEEN,
    KING
};

struct Piece {
    enum PieceType type;
    enum PieceColor color;
};

void print_board(struct Piece board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c%c ", 'A' + i, '1' + j);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    struct Piece board[BOARD_SIZE][BOARD_SIZE] = {0};
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j].type = (rand() % NUM_PIECES)? PAWN : KING;
            board[i][j].color = (rand() % 2)? WHITE : BLACK;
        }
    }

    print_board(board);

    return 0;
}