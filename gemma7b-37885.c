//Gemma-7B DATASET v1.0 Category: Chess AI ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MOVE_NUMBER 64

typedef struct Board {
    int board[MOVE_NUMBER];
    int white_to_move;
    int move_number;
} Board;

void initialize_board(Board *board) {
    board->board[0] = 1;
    board->board[1] = 1;
    board->board[2] = 1;
    board->board[3] = 1;
    board->board[4] = 1;
    board->board[5] = 1;
    board->board[6] = 1;
    board->board[7] = 1;
    board->board[56] = -1;
    board->board[57] = -1;
    board->board[58] = -1;
    board->board[59] = -1;
    board->board[60] = -1;
    board->board[61] = -1;
    board->board[62] = -1;
    board->board[63] = -1;
    board->white_to_move = 1;
    board->move_number = 0;
}

void make_move(Board *board, int move) {
    board->board[move] = board->white_to_move;
    board->move_number++;
    board->white_to_move = -board->white_to_move;
}

int main() {
    Board board;
    initialize_board(&board);
    make_move(&board, 10);
    make_move(&board, 15);
    make_move(&board, 20);
    make_move(&board, 30);

    printf("Move number: %d\n", board.move_number);
    printf("White to move: %d\n", board.white_to_move);
    printf("Board: \n");
    for (int i = 0; i < MOVE_NUMBER; i++) {
        printf("%d ", board.board[i]);
    }
    printf("\n");

    return 0;
}