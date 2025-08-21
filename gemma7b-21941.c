//Gemma-7B DATASET v1.0 Category: Checkers Game ; Style: portable
#include <stdio.h>
#include <stdlib.h>

#define MAX_BOARD_SIZE 64
#define MAX_MOVES 10

typedef struct Move {
    int from, to, piece;
} Move;

Move moves[MAX_MOVES];

int board[MAX_BOARD_SIZE] = {0};

void initializeBoard() {
    for (int i = 0; i < MAX_BOARD_SIZE; i++) {
        board[i] = 0;
    }
}

void placePiece(int from, int to, int piece) {
    board[to] = piece;
    board[from] = 0;
}

int isMoveValid(Move move) {
    if (move.from < 0 || move.from >= MAX_BOARD_SIZE) {
        return 0;
    }
    if (move.to < 0 || move.to >= MAX_BOARD_SIZE) {
        return 0;
    }
    if (board[move.from] == 0) {
        return 0;
    }
    if (board[move.to] != 0) {
        return 0;
    }
    return 1;
}

void makeMove(Move move) {
    placePiece(move.from, move.to, move.piece);
}

int main() {
    initializeBoard();
    moves[0].from = 0;
    moves[0].to = 1;
    moves[0].piece = 1;
    makeMove(moves[0]);

    moves[1].from = 1;
    moves[1].to = 2;
    moves[1].piece = 1;
    makeMove(moves[1]);

    moves[2].from = 2;
    moves[2].to = 3;
    moves[2].piece = 1;
    makeMove(moves[2]);

    for (int i = 0; i < MAX_MOVES; i++) {
        if (isMoveValid(moves[i])) {
            printf("Move %d: from %d to %d, piece %d\n", i + 1, moves[i].from, moves[i].to, moves[i].piece);
        }
    }

    return 0;
}