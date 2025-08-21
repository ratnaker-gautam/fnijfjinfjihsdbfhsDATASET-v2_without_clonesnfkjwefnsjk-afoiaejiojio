//Falcon-180B DATASET v1.0 Category: Chess engine ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 8
#define PIECE_SIZE 32
#define PIECE_DISTANCE (BOARD_SIZE * PIECE_SIZE)

typedef enum {
    WHITE,
    BLACK
} Color;

typedef enum {
    PAWN,
    KNIGHT,
    BISHOP,
    ROOK,
    QUEEN,
    KING
} PieceType;

typedef struct {
    int x, y;
    Color color;
    PieceType type;
} Piece;

Piece pieces[12][12];

void initBoard() {
    int i, j;
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            pieces[i][j].x = i * PIECE_SIZE;
            pieces[i][j].y = j * PIECE_SIZE;
            pieces[i][j].color = (i + j) % 2? WHITE : BLACK;
            pieces[i][j].type = (rand() % 6) == 0? PAWN : (PieceType) (rand() % 5);
        }
    }
}

void drawBoard() {
    int i, j;
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            if (pieces[i][j].color == WHITE) {
                printf(" W");
            } else {
                printf(" B");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    initBoard();
    drawBoard();
    return 0;
}