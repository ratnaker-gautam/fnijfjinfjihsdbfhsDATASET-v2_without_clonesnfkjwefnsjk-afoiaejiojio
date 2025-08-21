//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8

typedef enum { EMPTY, WHITE, BLACK } Piece;
typedef enum { PAWN = 1, KING = 100 } PieceType;

typedef struct {
    Piece board[BOARD_SIZE][BOARD_SIZE];
} ChessBoard;

void initializeBoard(ChessBoard *chess) {
    memset(chess->board, EMPTY, sizeof(chess->board));
    for (int i = 0; i < BOARD_SIZE; i++) {
        chess->board[1][i] = WHITE; // White pawns
        chess->board[6][i] = BLACK; // Black pawns
    }
    chess->board[0][4] = WHITE; // White king position
    chess->board[7][4] = BLACK; // Black king position
}

void printBoard(ChessBoard *chess) {
    printf("  a b c d e f g h\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", BOARD_SIZE - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (chess->board[i][j] == WHITE) {
                printf("W ");
            } else if (chess->board[i][j] == BLACK) {
                printf("B ");
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }
}

int evaluateBoard(ChessBoard *chess) {
    int whiteScore = 0, blackScore = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (chess->board[i][j] == WHITE) {
                whiteScore += PAWN;
            } else if (chess->board[i][j] == BLACK) {
                blackScore += PAWN;
            }
        }
    }
    return whiteScore - blackScore;
}

int minimax(ChessBoard *chess, int depth, int isMaximizing) {
    if (depth == 0) {
        return evaluateBoard(chess);
    }

    if (isMaximizing) {
        int bestValue = -1000;
        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                if (chess->board[i][j] == WHITE) { // Move white pieces
                    // Simplified move logic (forward)
                    if (i + 1 < BOARD_SIZE && chess->board[i + 1][j] == EMPTY) {
                        chess->board[i + 1][j] = WHITE;
                        chess->board[i][j] = EMPTY;
                        bestValue = (bestValue > minimax(chess, depth - 1, 0)) ? bestValue : minimax(chess, depth - 1, 0);
                        chess->board[i][j] = WHITE;
                        chess->board[i + 1][j] = EMPTY;
                    }
                }
            }
        }
        return bestValue;
    } else {
        int bestValue = 1000;
        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                if (chess->board[i][j] == BLACK) { // Move black pieces
                    if (i - 1 >= 0 && chess->board[i - 1][j] == EMPTY) {
                        chess->board[i - 1][j] = BLACK;
                        chess->board[i][j] = EMPTY;
                        bestValue = (bestValue < minimax(chess, depth - 1, 1)) ? bestValue : minimax(chess, depth - 1, 1);
                        chess->board[i][j] = BLACK;
                        chess->board[i - 1][j] = EMPTY;
                    }
                }
            }
        }
        return bestValue;
    }
}

void makeBestMove(ChessBoard *chess) {
    int bestValue = -1000;
    ChessBoard bestBoard = *chess;

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (chess->board[i][j] == WHITE) {
                // Simplified move logic (forward)
                if (i + 1 < BOARD_SIZE && chess->board[i + 1][j] == EMPTY) {
                    chess->board[i + 1][j] = WHITE;
                    chess->board[i][j] = EMPTY;
                    int moveValue = minimax(chess, 3, 0);
                    if (moveValue > bestValue) {
                        bestValue = moveValue;
                        bestBoard = *chess;
                    }
                    chess->board[i][j] = WHITE;
                    chess->board[i + 1][j] = EMPTY;
                }
            }
        }
    }
    *chess = bestBoard;
}

int main() {
    ChessBoard chess;
    initializeBoard(&chess);
    printf("Initial Chess Board:\n");
    printBoard(&chess);

    for (int turns = 0; turns < 10; turns++) {
        printf("\nTurn %d:\n", turns + 1);
        makeBestMove(&chess);
        printBoard(&chess);
    }

    return 0;
}