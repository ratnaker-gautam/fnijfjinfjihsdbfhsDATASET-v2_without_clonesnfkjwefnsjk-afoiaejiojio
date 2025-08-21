//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8
#define MAX_DEPTH 3
#define INF 10000

typedef enum { EMPTY, WHITE_PAWN, BLACK_PAWN } Piece;

typedef struct {
    Piece board[BOARD_SIZE][BOARD_SIZE];
} ChessBoard;

void initializeBoard(ChessBoard *chessBoard) {
    memset(chessBoard->board, EMPTY, sizeof(chessBoard->board));
    for (int i = 0; i < BOARD_SIZE; i++) {
        chessBoard->board[1][i] = WHITE_PAWN; // Place white pawns
        chessBoard->board[6][i] = BLACK_PAWN; // Place black pawns
    }
}

void printBoard(ChessBoard *chessBoard) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            switch (chessBoard->board[i][j]) {
                case EMPTY: printf(". "); break;
                case WHITE_PAWN: printf("P "); break;
                case BLACK_PAWN: printf("p "); break;
            }
        }
        printf("\n");
    }
}

int evaluateBoard(ChessBoard *chessBoard) {
    int score = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (chessBoard->board[i][j] == WHITE_PAWN) {
                score += 1; // White pawns add positive score
            } else if (chessBoard->board[i][j] == BLACK_PAWN) {
                score -= 1; // Black pawns subtract score
            }
        }
    }
    return score;
}

int minimax(ChessBoard *chessBoard, int depth, int isMaximizing) {
    if (depth == 0) return evaluateBoard(chessBoard);
    
    if (isMaximizing) {
        int bestValue = -INF;
        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                if (chessBoard->board[i][j] == WHITE_PAWN) {
                    // Move pawn forward if possible
                    if (i + 1 < BOARD_SIZE && chessBoard->board[i + 1][j] == EMPTY) {
                        ChessBoard newBoard = *chessBoard;
                        newBoard.board[i][j] = EMPTY;
                        newBoard.board[i + 1][j] = WHITE_PAWN;
                        int value = minimax(&newBoard, depth - 1, 0);
                        bestValue = (value > bestValue) ? value : bestValue;
                    }
                }
            }
        }
        return bestValue;
    } else {
        int bestValue = INF;
        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                if (chessBoard->board[i][j] == BLACK_PAWN) {
                    // Move pawn forward if possible
                    if (i - 1 >= 0 && chessBoard->board[i - 1][j] == EMPTY) {
                        ChessBoard newBoard = *chessBoard;
                        newBoard.board[i][j] = EMPTY;
                        newBoard.board[i - 1][j] = BLACK_PAWN;
                        int value = minimax(&newBoard, depth - 1, 1);
                        bestValue = (value < bestValue) ? value : bestValue;
                    }
                }
            }
        }
        return bestValue;
    }
}

void playGame() {
    ChessBoard chessBoard;
    initializeBoard(&chessBoard);
    printBoard(&chessBoard);
    
    while (1) {
        printf("AI is thinking...\n");
        int bestValue = minimax(&chessBoard, MAX_DEPTH, 1);
        printf("Best score: %d\n", bestValue);
        // Add code here to apply the best move to the board (sample code as exercise)
        
        // Print updated board
        printBoard(&chessBoard);
        
        // Let's assume the game goes on (implement player moves as an exercise)
    }
}

int main() {
    playGame();
    return 0;
}