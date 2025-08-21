//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>

#define BOARD_SIZE 8

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
} ChessBoard;

void initializeBoard(ChessBoard *chessBoard) {
    const char *initialSetup[BOARD_SIZE] = {
        "rnbqkbnr",
        "pppppppp",
        "........",
        "........",
        "........",
        "........",
        "PPPPPPPP",
        "RNBQKBNR"
    };

    for (int i = 0; i < BOARD_SIZE; i++) {
        strcpy(chessBoard->board[i], initialSetup[i]);
    }
}

void printBoard(ChessBoard *chessBoard) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", chessBoard->board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

bool isValidMove(char piece, int fromRow, int fromCol, int toRow, int toCol) {
    // Implement basic move validation for the pieces
    // This is simplified and should be expanded for a full chess game
    if (piece == 'P') return fromRow - 1 == toRow && fromCol == toCol; // Pawn move
    else if (piece == 'r' || piece == 'R') return fromRow == toRow || fromCol == toCol; // Rook move
    return true; // Default to valid for simplification
}

void makeMove(ChessBoard *chessBoard, int fromRow, int fromCol, int toRow, int toCol) {
    char piece = chessBoard->board[fromRow][fromCol];
    chessBoard->board[toRow][toCol] = piece;
    chessBoard->board[fromRow][fromCol] = '.';
}

int evaluateBoard(ChessBoard *chessBoard) {
    int score = 0;
    const char *pieceValues = "PNBRQK";

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            char piece = chessBoard->board[i][j];
            int value = 0;
            if (piece >= 'A' && piece <= 'Z') {
                value = (int)(strchr(pieceValues, piece) - pieceValues + 1);
            } else if (piece >= 'a' && piece <= 'z') {
                value = -(int)(strchr(pieceValues, piece - 32) - pieceValues + 1);
            }
            score += value;
        }
    }
    return score;
}

int minimax(ChessBoard *chessBoard, int depth, bool isMaximizing) {
    if (depth == 0) {
        return evaluateBoard(chessBoard);
    }

    int bestScore;
    if (isMaximizing) {
        bestScore = -10000;
        // Generate possible moves and evaluate
        // For routine simplicity, we assume making a valid move to the next square
        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                if (chessBoard->board[i][j] >= 'A' && chessBoard->board[i][j] <= 'Z') {
                    for (int rowOffset = -1; rowOffset <= 1; rowOffset++) {
                        for (int colOffset = -1; colOffset <= 1; colOffset++) {
                            if (rowOffset != 0 || colOffset != 0) {
                                int newRow = i + rowOffset;
                                int newCol = j + colOffset;
                                if (isValidMove(chessBoard->board[i][j], i, j, newRow, newCol)) {
                                    makeMove(chessBoard, i, j, newRow, newCol);
                                    int score = minimax(chessBoard, depth - 1, false);
                                    bestScore = score > bestScore ? score : bestScore;
                                    makeMove(chessBoard, newRow, newCol, i, j); // Undo move
                                }
                            }
                        }
                    }
                }
            }
        }
    } else {
        bestScore = 10000;
        // Simulate opponent's moves
        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                if (chessBoard->board[i][j] >= 'a' && chessBoard->board[i][j] <= 'z') {
                    for (int rowOffset = -1; rowOffset <= 1; rowOffset++) {
                        for (int colOffset = -1; colOffset <= 1; colOffset++) {
                            if (rowOffset != 0 || colOffset != 0) {
                                int newRow = i + rowOffset;
                                int newCol = j + colOffset;
                                if (isValidMove(chessBoard->board[i][j], i, j, newRow, newCol)) {
                                    makeMove(chessBoard, i, j, newRow, newCol);
                                    int score = minimax(chessBoard, depth - 1, true);
                                    bestScore = score < bestScore ? score : bestScore;
                                    makeMove(chessBoard, newRow, newCol, i, j); // Undo move
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return bestScore;
}

void playGame() {
    ChessBoard chessBoard;
    initializeBoard(&chessBoard);
    printBoard(&chessBoard);

    int fromRow, fromCol, toRow, toCol;
    while (true) {
        printf("Your move (fromRow fromCol toRow toCol): ");
        scanf("%d %d %d %d", &fromRow, &fromCol, &toRow, &toCol);

        if (isValidMove(chessBoard.board[fromRow][fromCol], fromRow, fromCol, toRow, toCol)) {
            makeMove(&chessBoard, fromRow, fromCol, toRow, toCol);
            printBoard(&chessBoard);

            // AI's turn
            int bestScore = -10000;
            int bestMove[4] = {0};
            for (int i = 0; i < BOARD_SIZE; i++) {
                for (int j = 0; j < BOARD_SIZE; j++) {
                    if (chessBoard.board[i][j] >= 'A' && chessBoard.board[i][j] <= 'Z') {
                        for (int rowOffset = -1; rowOffset <= 1; rowOffset++) {
                            for (int colOffset = -1; colOffset <= 1; colOffset++) {
                                if (rowOffset != 0 || colOffset != 0) {
                                    int newRow = i + rowOffset;
                                    int newCol = j + colOffset;
                                    if (isValidMove(chessBoard.board[i][j], i, j, newRow, newCol)) {
                                        makeMove(&chessBoard, i, j, newRow, newCol);
                                        int score = minimax(&chessBoard, 3, false);
                                        if (score > bestScore) {
                                            bestScore = score;
                                            bestMove[0] = i;
                                            bestMove[1] = j;
                                            bestMove[2] = newRow;
                                            bestMove[3] = newCol;
                                        }
                                        makeMove(&chessBoard, newRow, newCol, i, j); // Undo move
                                    }
                                }
                            }
                        }
                    }
                }
            }

            // Make the best move found by AI
            makeMove(&chessBoard, bestMove[0], bestMove[1], bestMove[2], bestMove[3]);
            printBoard(&chessBoard);
        } else {
            printf("Invalid move! Try again.\n");
        }
    }
}

int main() {
    printf("Welcome to the Chess AI!\n");
    playGame();
    return 0;
}