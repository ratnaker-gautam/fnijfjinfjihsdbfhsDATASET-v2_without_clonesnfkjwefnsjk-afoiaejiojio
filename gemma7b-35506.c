//Gemma-7B DATASET v1.0 Category: Checkers Game ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>

#define MAX_BOARD_SIZE 64

typedef struct Board {
    int board[MAX_BOARD_SIZE];
    int turn;
} Board;

void initializeBoard(Board *board) {
    board->board[0] = board->board[1] = 1;
    board->board[5] = board->board[6] = 1;
    board->board[16] = board->board[17] = 2;
    board->board[21] = board->board[22] = 2;
    board->board[MAX_BOARD_SIZE - 1] = 2;
    board->turn = 1;
}

void printBoard(Board *board) {
    for (int i = 0; i < MAX_BOARD_SIZE; i++) {
        printf("%c ", board->board[i] == 1 ? 'X' : 'O');
    }
    printf("\n");
}

int movePiece(Board *board, int from, int to) {
    if (board->board[from] == 0 || board->board[from] != board->turn) {
        return 0;
    }

    board->board[to] = board->board[from];
    board->board[from] = 0;

    board->turn = (board->turn == 1) ? 2 : 1;

    return 1;
}

int main() {
    Board board;
    initializeBoard(&board);

    printBoard(&board);

    movePiece(&board, 0, 5);
    movePiece(&board, 1, 6);
    movePiece(&board, 2, 13);

    printBoard(&board);

    return 0;
}