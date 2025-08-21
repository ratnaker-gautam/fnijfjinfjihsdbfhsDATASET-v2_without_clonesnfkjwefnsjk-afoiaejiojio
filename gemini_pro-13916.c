//GEMINI-pro DATASET v1.0 Category: Chess engine ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    char piece;
    Position position;
} Piece;

typedef struct {
    Piece pieces[BOARD_SIZE * BOARD_SIZE];
    int num_pieces;
} Board;

void init_board(Board *board) {
    board->num_pieces = 0;

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board->pieces[i * BOARD_SIZE + j].piece = ' ';
            board->pieces[i * BOARD_SIZE + j].position.x = i;
            board->pieces[i * BOARD_SIZE + j].position.y = j;
        }
    }

    // Place the white pieces
    board->pieces[0].piece = 'R';
    board->pieces[1].piece = 'N';
    board->pieces[2].piece = 'B';
    board->pieces[3].piece = 'Q';
    board->pieces[4].piece = 'K';
    board->pieces[5].piece = 'B';
    board->pieces[6].piece = 'N';
    board->pieces[7].piece = 'R';
    for (int i = 0; i < BOARD_SIZE; i++) {
        board->pieces[8 + i].piece = 'P';
    }

    // Place the black pieces
    for (int i = 0; i < BOARD_SIZE; i++) {
        board->pieces[48 + i].piece = 'p';
    }
    board->pieces[56].piece = 'r';
    board->pieces[57].piece = 'n';
    board->pieces[58].piece = 'b';
    board->pieces[59].piece = 'q';
    board->pieces[60].piece = 'k';
    board->pieces[61].piece = 'b';
    board->pieces[62].piece = 'n';
    board->pieces[63].piece = 'r';
}

void print_board(Board *board) {
    printf("   a b c d e f g h\n");
    printf(" +-----------------+\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d|", BOARD_SIZE - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf(" %c", board->pieces[i * BOARD_SIZE + j].piece);
        }
        printf(" |%d\n", BOARD_SIZE - i);
    }
    printf(" +-----------------+\n");
    printf("   a b c d e f g h\n");
}

int main() {
    Board board;
    init_board(&board);
    print_board(&board);

    return 0;
}