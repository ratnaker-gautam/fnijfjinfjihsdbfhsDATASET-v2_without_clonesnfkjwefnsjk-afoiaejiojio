//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define BOARD_SIZE 8

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
    bool whiteToMove;
} ChessGame;

void initializeBoard(ChessGame *game) {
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
        strcpy(game->board[i], initialSetup[i]);
    }
    game->whiteToMove = true;
}

void printBoard(const ChessGame *game) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", game->board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

int evaluateBoard(const ChessGame *game) {
    int score = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            char piece = game->board[i][j];
            if (piece >= 'a' && piece <= 'z') {
                score -= 1; // Simple evaluation for black pieces
            } else if (piece >= 'A' && piece <= 'Z') {
                score += 1; // Simple evaluation for white pieces
            }
        }
    }
    return score;
}

bool isMoveValid(const ChessGame *game, int fromRow, int fromCol, int toRow, int toCol) {
    char piece = game->board[fromRow][fromCol];
    if (piece == '.' || fromRow < 0 || fromRow >= BOARD_SIZE || fromCol < 0 || fromCol >= BOARD_SIZE ||
        toRow < 0 || toRow >= BOARD_SIZE || toCol < 0 || toCol >= BOARD_SIZE) {
        return false;
    }

    // Simple Pawn movement rules
    if (piece == 'P' && fromRow - toRow == 1 && fromCol == toCol && game->board[toRow][toCol] == '.') {
        return true;
    }
    if (piece == 'p' && toRow - fromRow == 1 && fromCol == toCol && game->board[toRow][toCol] == '.') {
        return true;
    }

    return false; // More complex rules can be added here
}

void makeMove(ChessGame *game, int fromRow, int fromCol, int toRow, int toCol) {
    game->board[toRow][toCol] = game->board[fromRow][fromCol];
    game->board[fromRow][fromCol] = '.';
    game->whiteToMove = !game->whiteToMove;
}

void getBestMove(ChessGame *game, int *bestRowFrom, int *bestColFrom, int *bestRowTo, int *bestColTo) {
    int bestScore = -9999;
    for (int fromRow = 0; fromRow < BOARD_SIZE; fromRow++) {
        for (int fromCol = 0; fromCol < BOARD_SIZE; fromCol++) {
            for (int toRow = 0; toRow < BOARD_SIZE; toRow++) {
                for (int toCol = 0; toCol < BOARD_SIZE; toCol++) {
                    if (isMoveValid(game, fromRow, fromCol, toRow, toCol)) {
                        ChessGame tempGame = *game;
                        makeMove(&tempGame, fromRow, fromCol, toRow, toCol);
                        int score = evaluateBoard(&tempGame);
                        if (score > bestScore) {
                            bestScore = score;
                            *bestRowFrom = fromRow;
                            *bestColFrom = fromCol;
                            *bestRowTo = toRow;
                            *bestColTo = toCol;
                        }
                    }
                }
            }
        }
    }
}

int main() {
    ChessGame game;
    initializeBoard(&game);
    
    while (true) {
        printBoard(&game);
        int fromRow, fromCol, toRow, toCol;

        if (game.whiteToMove) {
            printf("White's turn. Input move (fromRow fromCol toRow toCol): ");
            scanf("%d %d %d %d", &fromRow, &fromCol, &toRow, &toCol);

            if (isMoveValid(&game, fromRow, fromCol, toRow, toCol)) {
                makeMove(&game, fromRow, fromCol, toRow, toCol);
            } else {
                printf("Invalid move!\n");
            }
        } else {
            int bestFromRow, bestFromCol, bestToRow, bestToCol;
            getBestMove(&game, &bestFromRow, &bestFromCol, &bestToRow, &bestToCol);
            makeMove(&game, bestFromRow, bestFromCol, bestToRow, bestToCol);
            printf("Black (AI) plays from (%d, %d) to (%d, %d)\n", bestFromRow, bestFromCol, bestToRow, bestToCol);
        }
    }

    return 0;
}