//Falcon2-11B DATASET v1.0 Category: Chess engine ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WHITE 1
#define BLACK 2
#define EMPTY 0
#define SIZE 8

typedef struct {
    int color;
    int x;
    int y;
} Piece;

typedef struct {
    Piece pieces[SIZE][SIZE];
} Board;

void print_board(Board *board) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board->pieces[i][j].color == WHITE) {
                printf(" | ");
            } else if (board->pieces[i][j].color == BLACK) {
                printf(" | ");
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }
}

void move_piece(Board *board, int src_x, int src_y, int dest_x, int dest_y) {
    Piece src_piece = board->pieces[src_x][src_y];
    board->pieces[src_x][src_y] = board->pieces[dest_x][dest_y];
    board->pieces[dest_x][dest_y] = src_piece;
}

int main() {
    Board board;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board.pieces[i][j].color = EMPTY;
            board.pieces[i][j].x = 0;
            board.pieces[i][j].y = 0;
        }
    }

    board.pieces[3][3].color = WHITE;
    board.pieces[3][3].x = 3;
    board.pieces[3][3].y = 3;

    board.pieces[3][4].color = BLACK;
    board.pieces[3][4].x = 3;
    board.pieces[3][4].y = 4;

    board.pieces[4][4].color = WHITE;
    board.pieces[4][4].x = 4;
    board.pieces[4][4].y = 4;

    board.pieces[4][5].color = BLACK;
    board.pieces[4][5].x = 4;
    board.pieces[4][5].y = 5;

    board.pieces[5][5].color = WHITE;
    board.pieces[5][5].x = 5;
    board.pieces[5][5].y = 5;

    board.pieces[5][6].color = BLACK;
    board.pieces[5][6].x = 5;
    board.pieces[5][6].y = 6;

    board.pieces[6][6].color = WHITE;
    board.pieces[6][6].x = 6;
    board.pieces[6][6].y = 6;

    board.pieces[6][7].color = BLACK;
    board.pieces[6][7].x = 6;
    board.pieces[6][7].y = 7;

    board.pieces[7][7].color = WHITE;
    board.pieces[7][7].x = 7;
    board.pieces[7][7].y = 7;

    print_board(&board);

    move_piece(&board, 3, 3, 4, 5);
    print_board(&board);

    move_piece(&board, 4, 4, 5, 6);
    print_board(&board);

    move_piece(&board, 5, 5, 6, 7);
    print_board(&board);

    return 0;
}