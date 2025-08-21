//GEMINI-pro DATASET v1.0 Category: Chess AI ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8

typedef struct {
    int x, y;
} Position;

typedef struct {
    char type;
    int value;
} Piece;

typedef struct {
    Piece pieces[BOARD_SIZE][BOARD_SIZE];
} Board;

void print_board(Board* board) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", board->pieces[i][j].type);
        }
        printf("\n");
    }
}

int main() {
    Board board;

    // Initialize the board
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board.pieces[i][j].type = ' ';
            board.pieces[i][j].value = 0;
        }
    }

    // Place the pieces on the board
    board.pieces[0][0].type = 'r';
    board.pieces[0][1].type = 'n';
    board.pieces[0][2].type = 'b';
    board.pieces[0][3].type = 'q';
    board.pieces[0][4].type = 'k';
    board.pieces[0][5].type = 'b';
    board.pieces[0][6].type = 'n';
    board.pieces[0][7].type = 'r';
    for (int i = 0; i < BOARD_SIZE; i++) {
        board.pieces[1][i].type = 'p';
        board.pieces[6][i].type = 'P';
    }

    // Print the board
    print_board(&board);

    return 0;
}