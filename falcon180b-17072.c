//Falcon-180B DATASET v1.0 Category: Chess engine ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 8
#define WIDTH 8
#define BOARD_SIZE 64
#define NUM_PIECES 16
#define NUM_TYPES 6

typedef enum {
    WHITE,
    BLACK
} Color;

typedef enum {
    PAWN,
    ROOK,
    KNIGHT,
    BISHOP,
    QUEEN,
    KING
} PieceType;

typedef struct {
    int x;
    int y;
    Color color;
    PieceType type;
} Piece;

Piece board[BOARD_SIZE];

void initBoard() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            board[i * WIDTH + j].x = i;
            board[i * WIDTH + j].y = j;
            board[i * WIDTH + j].color = WHITE;
            board[i * WIDTH + j].type = (PieceType) (rand() % NUM_TYPES);
        }
    }
}

void printBoard() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%c ", 'a' + board[i * WIDTH + j].x);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    initBoard();
    printBoard();
    return 0;
}