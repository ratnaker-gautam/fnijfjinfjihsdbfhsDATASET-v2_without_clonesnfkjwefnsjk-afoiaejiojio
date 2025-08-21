//GEMINI-pro DATASET v1.0 Category: Game ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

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
}

void print_board(Board *board) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c", board->pieces[i * BOARD_SIZE + j].piece);
        }
        printf("\n");
    }
}

int main() {
    Board board;

    init_board(&board);

    // Place the pieces on the board
    board.pieces[0].piece = 'R';
    board.pieces[1].piece = 'N';
    board.pieces[2].piece = 'B';
    board.pieces[3].piece = 'Q';
    board.pieces[4].piece = 'K';
    board.pieces[5].piece = 'B';
    board.pieces[6].piece = 'N';
    board.pieces[7].piece = 'R';

    for (int i = 0; i < BOARD_SIZE; i++) {
        board.pieces[i + 8].piece = 'P';
        board.pieces[i + 48].piece = 'p';
    }

    // Print the board
    print_board(&board);

    return 0;
}