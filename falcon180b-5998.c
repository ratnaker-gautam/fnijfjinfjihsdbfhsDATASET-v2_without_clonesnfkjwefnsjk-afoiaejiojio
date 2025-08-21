//Falcon-180B DATASET v1.0 Category: Chess AI ; Style: grateful
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8
#define PIECE_TYPES 6

enum piece_type {
    EMPTY,
    PAWN,
    KNIGHT,
    BISHOP,
    ROOK,
    QUEEN,
    KING
};

enum color {
    WHITE,
    BLACK
};

struct piece {
    enum piece_type type;
    enum color color;
};

void init_board(struct piece board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j].type = EMPTY;
        }
    }
}

void print_board(struct piece board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            switch (board[i][j].type) {
                case EMPTY:
                    printf("-");
                    break;
                case PAWN:
                    printf("P");
                    break;
                case KNIGHT:
                    printf("N");
                    break;
                case BISHOP:
                    printf("B");
                    break;
                case ROOK:
                    printf("R");
                    break;
                case QUEEN:
                    printf("Q");
                    break;
                case KING:
                    printf("K");
                    break;
            }
        }
        printf("\n");
    }
}

int main() {
    struct piece board[BOARD_SIZE][BOARD_SIZE];
    init_board(board);
    print_board(board);
    return 0;
}