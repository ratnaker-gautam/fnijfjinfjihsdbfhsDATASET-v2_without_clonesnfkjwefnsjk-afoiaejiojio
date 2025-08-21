//GEMINI-pro DATASET v1.0 Category: Chess engine ; Style: scientific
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

    // Place the white pieces
    for (int i = 0; i < BOARD_SIZE; i++) {
        board->pieces[board->num_pieces++] = (Piece) {
            .piece = 'P',
            .position = {
                .x = i,
                .y = 1
            }
        };
    }

    board->pieces[board->num_pieces++] = (Piece) {
        .piece = 'R',
        .position = {
            .x = 0,
            .y = 0
        }
    };

    board->pieces[board->num_pieces++] = (Piece) {
        .piece = 'N',
        .position = {
            .x = 1,
            .y = 0
        }
    };

    board->pieces[board->num_pieces++] = (Piece) {
        .piece = 'B',
        .position = {
            .x = 2,
            .y = 0
        }
    };

    board->pieces[board->num_pieces++] = (Piece) {
        .piece = 'Q',
        .position = {
            .x = 3,
            .y = 0
        }
    };

    board->pieces[board->num_pieces++] = (Piece) {
        .piece = 'K',
        .position = {
            .x = 4,
            .y = 0
        }
    };

    board->pieces[board->num_pieces++] = (Piece) {
        .piece = 'B',
        .position = {
            .x = 5,
            .y = 0
        }
    };

    board->pieces[board->num_pieces++] = (Piece) {
        .piece = 'N',
        .position = {
            .x = 6,
            .y = 0
        }
    };

    board->pieces[board->num_pieces++] = (Piece) {
        .piece = 'R',
        .position = {
            .x = 7,
            .y = 0
        }
    };

    // Place the black pieces
    for (int i = 0; i < BOARD_SIZE; i++) {
        board->pieces[board->num_pieces++] = (Piece) {
            .piece = 'p',
            .position = {
                .x = i,
                .y = 6
            }
        };
    }

    board->pieces[board->num_pieces++] = (Piece) {
        .piece = 'r',
        .position = {
            .x = 0,
            .y = 7
        }
    };

    board->pieces[board->num_pieces++] = (Piece) {
        .piece = 'n',
        .position = {
            .x = 1,
            .y = 7
        }
    };

    board->pieces[board->num_pieces++] = (Piece) {
        .piece = 'b',
        .position = {
            .x = 2,
            .y = 7
        }
    };

    board->pieces[board->num_pieces++] = (Piece) {
        .piece = 'q',
        .position = {
            .x = 3,
            .y = 7
        }
    };

    board->pieces[board->num_pieces++] = (Piece) {
        .piece = 'k',
        .position = {
            .x = 4,
            .y = 7
        }
    };

    board->pieces[board->num_pieces++] = (Piece) {
        .piece = 'b',
        .position = {
            .x = 5,
            .y = 7
        }
    };

    board->pieces[board->num_pieces++] = (Piece) {
        .piece = 'n',
        .position = {
            .x = 6,
            .y = 7
        }
    };

    board->pieces[board->num_pieces++] = (Piece) {
        .piece = 'r',
        .position = {
            .x = 7,
            .y = 7
        }
    };
}

void print_board(Board *board) {
    for (int y = 0; y < BOARD_SIZE; y++) {
        for (int x = 0; x < BOARD_SIZE; x++) {
            Piece piece = board->pieces[y * BOARD_SIZE + x];
            printf("%c ", piece.piece);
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