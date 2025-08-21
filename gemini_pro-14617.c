//GEMINI-pro DATASET v1.0 Category: Chess engine ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8
#define WHITE 1
#define BLACK -1

typedef struct {
    int x, y;
} Position;

typedef struct {
    int type;
    Position position;
} Piece;

typedef struct {
    Piece pieces[BOARD_SIZE * BOARD_SIZE];
    int active_player;
} Board;

void init_board(Board *board) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board->pieces[i * BOARD_SIZE + j].type = 0;
            board->pieces[i * BOARD_SIZE + j].position.x = i;
            board->pieces[i * BOARD_SIZE + j].position.y = j;
        }
    }

    // Place the pawns
    for (int i = 0; i < BOARD_SIZE; i++) {
        board->pieces[i].type = WHITE;
        board->pieces[i + BOARD_SIZE * 6].type = BLACK;
    }

    // Place the rooks
    board->pieces[0].type = WHITE;
    board->pieces[7].type = WHITE;
    board->pieces[BOARD_SIZE * 7].type = BLACK;
    board->pieces[BOARD_SIZE * 7 + 7].type = BLACK;

    // Place the knights
    board->pieces[1].type = WHITE;
    board->pieces[6].type = WHITE;
    board->pieces[BOARD_SIZE * 7 + 1].type = BLACK;
    board->pieces[BOARD_SIZE * 7 + 6].type = BLACK;

    // Place the bishops
    board->pieces[2].type = WHITE;
    board->pieces[5].type = WHITE;
    board->pieces[BOARD_SIZE * 7 + 2].type = BLACK;
    board->pieces[BOARD_SIZE * 7 + 5].type = BLACK;

    // Place the queen
    board->pieces[3].type = WHITE;
    board->pieces[BOARD_SIZE * 7 + 3].type = BLACK;

    // Place the king
    board->pieces[4].type = WHITE;
    board->pieces[BOARD_SIZE * 7 + 4].type = BLACK;

    board->active_player = WHITE;
}

void print_board(Board *board) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d", (i + 1));
    }
    printf("\n");

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board->pieces[i * BOARD_SIZE + j].type == WHITE) {
                printf("W");
            } else if (board->pieces[i * BOARD_SIZE + j].type == BLACK) {
                printf("B");
            } else {
                printf(".");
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