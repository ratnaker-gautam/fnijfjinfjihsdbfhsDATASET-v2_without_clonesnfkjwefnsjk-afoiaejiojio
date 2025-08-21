//Gemma-7B DATASET v1.0 Category: Chess AI ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BOARD_SIZE 64

typedef struct Move {
    int from, to, piece;
} Move;

Move makeMove(int from, int to, int piece) {
    Move move;
    move.from = from;
    move.to = to;
    move.piece = piece;
    return move;
}

int evaluateBoard(Move move) {
    int board[MAX_BOARD_SIZE] = {0};
    board[move.from] = -1;
    board[move.to] = move.piece;
    return calculateBoardValue(board);
}

int calculateBoardValue(int *board) {
    int value = 0;
    for (int i = 0; i < MAX_BOARD_SIZE; i++) {
        if (board[i] != 0) {
            switch (board[i]) {
                case 1:
                    value += 10;
                    break;
                case 2:
                    value += 20;
                    break;
                case 3:
                    value += 30;
                    break;
                case 4:
                    value += 40;
                    break;
                case 5:
                    value += 50;
                    break;
                case 6:
                    value += 60;
                    break;
            }
        }
    }
    return value;
}

int main() {
    Move move = makeMove(5, 10, 2);
    int evaluation = evaluateBoard(move);
    printf("The evaluation of the move is: %d", evaluation);
    return 0;
}