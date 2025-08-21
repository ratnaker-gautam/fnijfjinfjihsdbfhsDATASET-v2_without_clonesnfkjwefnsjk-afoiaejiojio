//Falcon2-11B DATASET v1.0 Category: Chess engine ; Style: careful
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int x, y;
} Position;

typedef enum {
    PIECE_KING, PIECE_QUEEN, PIECE_BISHOP, PIECE_KNIGHT, PIECE_ROOK, PIECE_PAWN
} PieceType;

typedef struct {
    Position position;
    PieceType type;
} Piece;

typedef struct {
    int whiteKing;
    int blackKing;
    int whiteQueen;
    int blackQueen;
    int whiteBishops;
    int blackBishops;
    int whiteKnights;
    int blackKnights;
    int whiteRooks;
    int blackRooks;
    int whitePawns;
    int blackPawns;
} Board;

void printBoard(Board board) {
    printf("    a b c d e f g h\n");
    printf("  8  7  6  5  4  3  2  1\n");
    printf("  8  7  6  5  4  3  2  1\n");
    printf("  8  7  6  5  4  3  2  1\n");
    printf("  8  7  6  5  4  3  2  1\n");
    printf("  8  7  6  5  4  3  2  1\n");
    printf("  8  7  6  5  4  3  2  1\n");
    printf("  8  7  6  5  4  3  2  1\n");
    printf("  8  7  6  5  4  3  2  1\n");
}

int main() {
    Board board = {
        0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0
    };

    printBoard(board);

    return 0;
}