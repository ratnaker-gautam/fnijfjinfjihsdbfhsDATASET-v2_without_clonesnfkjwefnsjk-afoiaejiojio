//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 8

typedef enum { EMPTY, WHITE, BLACK } Piece;
typedef enum { FALSE, TRUE } Bool;

typedef struct {
    Piece board[SIZE][SIZE];
} ChessBoard;

void initializeBoard(ChessBoard *chess);
void displayBoard(ChessBoard *chess);
Bool isValidMove(ChessBoard *chess, int srcRow, int srcCol, int destRow, int destCol);
void generateRandomMove(ChessBoard *chess, Piece player);
void movePiece(ChessBoard *chess, int srcRow, int srcCol, int destRow, int destCol);

int main() {
    ChessBoard chess;
    initializeBoard(&chess);
    
    Piece currentPlayer = WHITE;
    while (TRUE) {
        displayBoard(&chess);
        generateRandomMove(&chess, currentPlayer);
        currentPlayer = (currentPlayer == WHITE) ? BLACK : WHITE; // Toggle player
    }

    return 0;
}

void initializeBoard(ChessBoard *chess) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            chess->board[i][j] = EMPTY;
        }
    }
    // Initialize pieces (simplified)
    for (int i = 0; i < SIZE; i++) {
        chess->board[1][i] = WHITE; // White pawns
        chess->board[6][i] = BLACK; // Black pawns
    }
    chess->board[0][0] = chess->board[0][7] = WHITE; // White rooks
    chess->board[7][0] = chess->board[7][7] = BLACK; // Black rooks
}

void displayBoard(ChessBoard *chess) {
    printf("  a b c d e f g h\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", SIZE - i);
        for (int j = 0; j < SIZE; j++) {
            switch (chess->board[i][j]) {
                case EMPTY: printf(". "); break;
                case WHITE: printf("W "); break;
                case BLACK: printf("B "); break;
            }
        }
        printf("\n");
    }
    printf("\n");
}

Bool isValidMove(ChessBoard *chess, int srcRow, int srcCol, int destRow, int destCol) {
    // Basic validation: check bounds and if destination is empty or opponent's piece
    if (srcRow < 0 || srcRow >= SIZE || srcCol < 0 || srcCol >= SIZE ||
        destRow < 0 || destRow >= SIZE || destCol < 0 || destCol >= SIZE) {
        return FALSE;
    }
    Piece movingPiece = chess->board[srcRow][srcCol];
    Piece targetPiece = chess->board[destRow][destCol];
    return (movingPiece != EMPTY && (targetPiece == EMPTY || targetPiece != movingPiece));
}

void generateRandomMove(ChessBoard *chess, Piece player) {
    srand(time(NULL));
    int srcRow, srcCol, destRow, destCol;

    do {
        srcRow = rand() % SIZE;
        srcCol = rand() % SIZE;
        destRow = rand() % SIZE;
        destCol = rand() % SIZE;
    } while (!isValidMove(chess, srcRow, srcCol, destRow, destCol));

    movePiece(chess, srcRow, srcCol, destRow, destCol);
    printf("Player %s moved from [%d,%d] to [%d,%d]\n", (player == WHITE) ? "White" : "Black", srcRow, srcCol, destRow, destCol);
}

void movePiece(ChessBoard *chess, int srcRow, int srcCol, int destRow, int destCol) {
    chess->board[destRow][destCol] = chess->board[srcRow][srcCol];
    chess->board[srcRow][srcCol] = EMPTY;
}