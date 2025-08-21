//Code Llama-13B DATASET v1.0 Category: Checkers Game ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_DIM 8
#define MAX_SQUARES (MAX_DIM * MAX_DIM)
#define MAX_PIECES (MAX_SQUARES / 2)

typedef struct {
    int row;
    int col;
} Square;

typedef struct {
    Square square;
    int player;
} Piece;

void init_game(Piece pieces[MAX_PIECES]) {
    for (int i = 0; i < MAX_PIECES; i++) {
        pieces[i].square.row = i / MAX_DIM;
        pieces[i].square.col = i % MAX_DIM;
        pieces[i].player = i % 2;
    }
}

void print_board(Piece pieces[MAX_PIECES]) {
    for (int row = 0; row < MAX_DIM; row++) {
        for (int col = 0; col < MAX_DIM; col++) {
            int piece_index = row * MAX_DIM + col;
            if (piece_index < MAX_PIECES) {
                if (pieces[piece_index].player == 0) {
                    printf("X");
                } else {
                    printf("O");
                }
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    Piece pieces[MAX_PIECES];
    init_game(pieces);

    print_board(pieces);

    return 0;
}