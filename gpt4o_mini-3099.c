//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 8
#define EMPTY 0
#define WHITE_PAWN 1
#define BLACK_PAWN -1

typedef struct {
    int board[SIZE][SIZE];
} ChessBoard;

void initializeBoard(ChessBoard *chessBoard) {
    memset(chessBoard->board, 0, sizeof(chessBoard->board));
    for (int i = 0; i < SIZE; i++) {
        chessBoard->board[1][i] = WHITE_PAWN;
        chessBoard->board[6][i] = BLACK_PAWN;
    }
}

void printBoard(ChessBoard *chessBoard) {
    for (int i = SIZE - 1; i >= 0; i--) {
        for (int j = 0; j < SIZE; j++) {
            char piece;
            switch (chessBoard->board[i][j]) {
                case WHITE_PAWN: piece = 'P'; break;
                case BLACK_PAWN: piece = 'p'; break;
                default: piece = '.'; break;
            }
            printf("%c ", piece);
        }
        printf("\n");
    }
    printf("\n");
}

int evaluateBoard(ChessBoard *chessBoard) {
    int score = 0;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            score += chessBoard->board[i][j];
        }
    }
    return score;
}

int minimax(ChessBoard *chessBoard, int depth, int maximizingPlayer) {
    int score = evaluateBoard(chessBoard);
    if (depth == 0 || abs(score) == 100) {
        return score;
    }

    if (maximizingPlayer) {
        int bestScore = -1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (chessBoard->board[i][j] == WHITE_PAWN) { 
                    if (i + 1 < SIZE && chessBoard->board[i + 1][j] == EMPTY) {
                        chessBoard->board[i][j] = EMPTY;
                        chessBoard->board[i + 1][j] = WHITE_PAWN;
                        bestScore = (bestScore > minimax(chessBoard, depth - 1, 0)) ? bestScore : minimax(chessBoard, depth - 1, 0);
                        chessBoard->board[i + 1][j] = EMPTY;
                        chessBoard->board[i][j] = WHITE_PAWN;
                    }
                }
            }
        }
        return bestScore;
    } else {
        int bestScore = 1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (chessBoard->board[i][j] == BLACK_PAWN) { 
                    if (i - 1 >= 0 && chessBoard->board[i - 1][j] == EMPTY) {
                        chessBoard->board[i][j] = EMPTY;
                        chessBoard->board[i - 1][j] = BLACK_PAWN;
                        bestScore = (bestScore < minimax(chessBoard, depth - 1, 1)) ? bestScore : minimax(chessBoard, depth - 1, 1);
                        chessBoard->board[i - 1][j] = EMPTY;
                        chessBoard->board[i][j] = BLACK_PAWN;
                    }
                }
            }
        }
        return bestScore;
    }
}

void makeMove(ChessBoard *chessBoard, int fromRow, int fromCol, int toRow, int toCol) {
    chessBoard->board[toRow][toCol] = chessBoard->board[fromRow][fromCol];
    chessBoard->board[fromRow][fromCol] = EMPTY;
}

int main() {
    ChessBoard chessBoard;
    initializeBoard(&chessBoard);
    printBoard(&chessBoard);
    
    while (1) {
        int fromRow, fromCol, toRow, toCol;
        printf("Enter your move (fromRow fromCol toRow toCol): ");
        scanf("%d %d %d %d", &fromRow, &fromCol, &toRow, &toCol);

        if (chessBoard.board[fromRow][fromCol] == WHITE_PAWN) {
            makeMove(&chessBoard, fromRow, fromCol, toRow, toCol);
        } else {
            printf("Invalid move! Try again.\n");
            continue;
        }

        printBoard(&chessBoard);

        printf("AI's turn...\n");
        minimax(&chessBoard, 3, 0);
        printBoard(&chessBoard);
    }
    return 0;
}