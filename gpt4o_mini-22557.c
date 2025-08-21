//GPT-4o-mini DATASET v1.0 Category: Chess engine ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 8

typedef enum { EMPTY, WHITE_PAWN, WHITE_KNIGHT, WHITE_BISHOP, WHITE_ROOK, WHITE_QUEEN, WHITE_KING, BLACK_PAWN, BLACK_KNIGHT, BLACK_BISHOP, BLACK_ROOK, BLACK_QUEEN, BLACK_KING } Piece;

const char *pieceSymbols[] = { ".", "P", "N", "B", "R", "Q", "K", "p", "n", "b", "r", "q", "k" };

typedef struct {
    Piece board[SIZE][SIZE];
} ChessBoard;

void initializeBoard(ChessBoard *chessboard) {
    memset(chessboard->board, EMPTY, sizeof(chessboard->board));
    for (int i = 0; i < SIZE; i++) {
        chessboard->board[1][i] = WHITE_PAWN;
        chessboard->board[6][i] = BLACK_PAWN;
    }
    chessboard->board[0][0] = chessboard->board[0][7] = WHITE_ROOK;
    chessboard->board[0][1] = chessboard->board[0][6] = WHITE_KNIGHT;
    chessboard->board[0][2] = chessboard->board[0][5] = WHITE_BISHOP;
    chessboard->board[0][3] = WHITE_QUEEN;
    chessboard->board[0][4] = WHITE_KING;

    chessboard->board[7][0] = chessboard->board[7][7] = BLACK_ROOK;
    chessboard->board[7][1] = chessboard->board[7][6] = BLACK_KNIGHT;
    chessboard->board[7][2] = chessboard->board[7][5] = BLACK_BISHOP;
    chessboard->board[7][3] = BLACK_QUEEN;
    chessboard->board[7][4] = BLACK_KING;
}

void printBoard(ChessBoard *chessboard) {
    printf("  a b c d e f g h\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", 8 - i);
        for (int j = 0; j < SIZE; j++) {
            printf("%s ", pieceSymbols[chessboard->board[i][j]]);
        }
        printf("\n");
    }
    printf("\n");
}

int isMoveValid(ChessBoard *chessboard, int startRow, int startCol, int endRow, int endCol) {
    // Basic move validation (no checkmate or special rules)
    if (startRow < 0 || startRow >= SIZE || startCol < 0 || startCol >= SIZE ||
        endRow < 0 || endRow >= SIZE || endCol < 0 || endCol >= SIZE) {
        return 0;
    }
    if (chessboard->board[startRow][startCol] == EMPTY) {
        return 0; // No piece to move
    }
    if (chessboard->board[endRow][endCol] != EMPTY) {
        return 0; // Cannot land on own piece
    }
    return 1;
}

void movePiece(ChessBoard *chessboard, int startRow, int startCol, int endRow, int endCol) {
    if (isMoveValid(chessboard, startRow, startCol, endRow, endCol)) {
        chessboard->board[endRow][endCol] = chessboard->board[startRow][startCol];
        chessboard->board[startRow][startCol] = EMPTY;
    }
}

void getUserInput(int *startRow, int *startCol, int *endRow, int *endCol) {
    char input[5];
    printf("Enter your move (e.g., e2 e4): ");
    fgets(input, sizeof(input), stdin);
    *startCol = input[0] - 'a';
    *startRow = 8 - (input[1] - '0');
    *endCol = input[3] - 'a';
    *endRow = 8 - (input[4] - '0');
}

int main() {
    ChessBoard chessboard;
    initializeBoard(&chessboard);
    while (1) {
        printBoard(&chessboard);
        int startRow, startCol, endRow, endCol;
        getUserInput(&startRow, &startCol, &endRow, &endCol);
        movePiece(&chessboard, startRow, startCol, endRow, endCol);
        // You can implement turn changes and AI logic here!
    }
    return 0;
}