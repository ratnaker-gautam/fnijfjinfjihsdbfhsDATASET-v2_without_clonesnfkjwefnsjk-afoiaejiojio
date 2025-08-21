//Falcon-180B DATASET v1.0 Category: Chess AI ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 8
#define COLS 8
#define PIECES 16
#define START_POS 4
#define MOVES 8

typedef struct {
    int row;
    int col;
} Position;

Position board[PIECES];
char piece[PIECES];

void initBoard() {
    int i;
    for (i = 0; i < PIECES; i++) {
        board[i].row = START_POS;
        board[i].col = i % COLS;
        piece[i] = i < 8? 'P' : 'p';
    }
}

void printBoard() {
    int i;
    for (i = 0; i < ROWS; i++) {
        printf("  %d  ", i);
    }
    printf("\n");
    for (i = 0; i < PIECES; i++) {
        printf(" %c ", piece[i]);
    }
    printf("\n");
}

int isValidMove(Position from, Position to) {
    int dx = to.col - from.col;
    int dy = to.row - from.row;
    return dx == 0 || dy == 0;
}

int main() {
    srand(time(NULL));
    initBoard();
    printBoard();
    int moves = 0;
    while (moves < MOVES) {
        int from = rand() % PIECES;
        int to = rand() % PIECES;
        while (!isValidMove(board[from], board[to])) {
            to = rand() % PIECES;
        }
        board[to].row = board[from].row;
        board[to].col = board[from].col;
        board[from].row = START_POS;
        board[from].col = board[from].col + (board[from].row - START_POS) / 2;
        piece[to] = piece[from];
        piece[from] = '.';
        printBoard();
        moves++;
    }
    return 0;
}