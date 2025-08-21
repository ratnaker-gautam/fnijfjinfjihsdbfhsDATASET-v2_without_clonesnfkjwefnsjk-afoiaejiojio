//Falcon-180B DATASET v1.0 Category: Chess AI ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 8
#define PIECE_COUNT 16
#define PIECE_EMPTY -1
#define PIECE_VALUE 100

typedef struct {
    int position;
    int value;
} Piece;

Piece board[BOARD_SIZE][BOARD_SIZE];
int pieceCount;

void initBoard() {
    srand(time(NULL));
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j].position = PIECE_EMPTY;
        }
    }
    pieceCount = 0;
}

void placePiece(int x, int y) {
    if (pieceCount >= PIECE_COUNT) {
        return;
    }
    board[x][y].position = pieceCount;
    board[x][y].value = rand() % PIECE_VALUE + 1;
    pieceCount++;
}

void printBoard() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j].position == PIECE_EMPTY) {
                printf("- ");
            } else {
                printf("%d ", board[i][j].value);
            }
        }
        printf("\n");
    }
}

int main() {
    initBoard();
    int x, y;
    while (pieceCount < PIECE_COUNT) {
        x = rand() % BOARD_SIZE;
        y = rand() % BOARD_SIZE;
        if (board[x][y].position == PIECE_EMPTY) {
            placePiece(x, y);
        }
    }
    printBoard();
    return 0;
}