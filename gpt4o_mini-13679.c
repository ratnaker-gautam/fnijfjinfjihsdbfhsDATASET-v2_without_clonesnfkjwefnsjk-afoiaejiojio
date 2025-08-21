//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define SIZE 8

typedef enum { EMPTY, PAWN, ROOK, KNIGHT, BISHOP, QUEEN, KING } PieceType;

typedef struct {
    PieceType type;
    bool isWhite;
} Piece;

typedef struct {
    Piece* squares[SIZE][SIZE];
} Board;

void initializeBoard(Board* board) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            board->squares[i][j] = NULL;
        }
    }

    // Place pawns
    for (int j = 0; j < SIZE; j++) {
        board->squares[1][j] = malloc(sizeof(Piece));
        board->squares[1][j]->type = PAWN;
        board->squares[1][j]->isWhite = true;

        board->squares[6][j] = malloc(sizeof(Piece));
        board->squares[6][j]->type = PAWN;
        board->squares[6][j]->isWhite = false;
    }

    // Place rooks
    board->squares[0][0] = malloc(sizeof(Piece));
    board->squares[0][0]->type = ROOK;
    board->squares[0][0]->isWhite = true;

    board->squares[0][7] = malloc(sizeof(Piece));
    board->squares[0][7]->type = ROOK;
    board->squares[0][7]->isWhite = true;

    board->squares[7][0] = malloc(sizeof(Piece));
    board->squares[7][0]->type = ROOK;
    board->squares[7][0]->isWhite = false;

    board->squares[7][7] = malloc(sizeof(Piece));
    board->squares[7][7]->type = ROOK;
    board->squares[7][7]->isWhite = false;

    // Add more pieces like knights, bishops, etc., similarly
}

void printBoard(const Board* board) {
    for (int i = SIZE - 1; i >= 0; i--) {
        for (int j = 0; j < SIZE; j++) {
            if (board->squares[i][j] == NULL) {
                printf(" . ");
            } else {
                char pieceChar;
                switch (board->squares[i][j]->type) {
                    case PAWN:   pieceChar = 'P'; break;
                    case ROOK:   pieceChar = 'R'; break;
                    case KNIGHT: pieceChar = 'N'; break;
                    case BISHOP: pieceChar = 'B'; break;
                    case QUEEN:  pieceChar = 'Q'; break;
                    case KING:   pieceChar = 'K'; break;
                    default:     pieceChar = '?'; break;
                }
                printf(" %c ", board->squares[i][j]->isWhite ? pieceChar : pieceChar + 32);
            }
        }
        printf("\n");
    }
}

bool isValidMove(const Board* board, int startX, int startY, int endX, int endY) {
    // Placeholder for move validation logic
    return true; // allows all moves for this basic version
}

void movePiece(Board* board, int startX, int startY, int endX, int endY) {
    if (isValidMove(board, startX, startY, endX, endY)) {
        board->squares[endX][endY] = board->squares[startX][startY];
        board->squares[startX][startY] = NULL;
    }
}

void freeBoard(Board* board) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board->squares[i][j] != NULL) {
                free(board->squares[i][j]);
            }
        }
    }
}

int main() {
    Board board;
    initializeBoard(&board);
    printBoard(&board);

    // Example move (1, 0) to (3, 0)
    movePiece(&board, 1, 0, 3, 0);
    printf("\nAfter moving:\n");
    printBoard(&board);

    freeBoard(&board);
    return 0;
}