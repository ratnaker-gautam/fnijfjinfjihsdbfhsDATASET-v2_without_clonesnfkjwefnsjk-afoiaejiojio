//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define SIZE 8

typedef struct {
    char board[SIZE][SIZE];
    bool whiteToMove;
} GameState;

void initializeBoard(GameState *game) {
    const char *initial[] = {
        "rnbqkbnr",
        "pppppppp",
        "........",
        "........",
        "........",
        "........",
        "PPPPPPPP",
        "RNBQKBNR"
    };
    for (int i = 0; i < SIZE; i++) {
        strncpy(game->board[i], initial[i], SIZE);
    }
    game->whiteToMove = true;
}

void printBoard(GameState *game) {
    printf("\n  a b c d e f g h\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", SIZE - i);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", game->board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

bool isValidMove(int startX, int startY, int endX, int endY, GameState *game) {
    char piece = game->board[startX][startY];
    
    // Check if the move is on board
    if (endX < 0 || endX >= SIZE || endY < 0 || endY >= SIZE) {
        return false;
    }
    
    // Add logic for piece movement validation here (simplified)
    if (piece == '.' || (game->whiteToMove && piece >= 'a') || (!game->whiteToMove && piece <= 'Z')) {
        return false;  // Invalid move
    }

    return true; // Placeholder for valid piece movement
}

void makeMove(int startX, int startY, int endX, int endY, GameState *game) {
    char piece = game->board[startX][startY];
    game->board[endX][endY] = piece;
    game->board[startX][startY] = '.';
}

void undoMove(int startX, int startY, int endX, int endY, GameState *game, char capturedPiece) {
    char piece = game->board[endX][endY];
    game->board[startX][startY] = piece;
    game->board[endX][endY] = capturedPiece;
}

int evaluateBoard(GameState *game) {
    // Simplified evaluation of the board state
    int value = 0;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            char piece = game->board[i][j];
            if (piece == 'P') value += 1;
            if (piece == 'p') value -= 1;
            // More pieces can be added here for scoring
        }
    }
    return value;
}

int minimax(GameState *game, int depth, bool maximizingPlayer) {
    if (depth == 0) {
        return evaluateBoard(game);
    }

    if (maximizingPlayer) {
        int maxEval = -10000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (game->board[i][j] != '.' && game->whiteToMove) {
                    for (int x = 0; x < SIZE; x++) {
                        for (int y = 0; y < SIZE; y++) {
                            if (isValidMove(i, j, x, y, game)) {
                                char capturedPiece = game->board[x][y];
                                makeMove(i, j, x, y, game);
                                int eval = minimax(game, depth - 1, false);
                                undoMove(i, j, x, y, game, capturedPiece);
                                maxEval = (eval > maxEval) ? eval : maxEval;
                            }
                        }
                    }
                }
            }
        }
        return maxEval;
    } else {
        int minEval = 10000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (game->board[i][j] != '.' && !game->whiteToMove) {
                    for (int x = 0; x < SIZE; x++) {
                        for (int y = 0; y < SIZE; y++) {
                            if (isValidMove(i, j, x, y, game)) {
                                char capturedPiece = game->board[x][y];
                                makeMove(i, j, x, y, game);
                                int eval = minimax(game, depth - 1, true);
                                undoMove(i, j, x, y, game, capturedPiece);
                                minEval = (eval < minEval) ? eval : minEval;
                            }
                        }
                    }
                }
            }
        }
        return minEval;
    }
}

void findBestMove(GameState *game) {
    int bestVal = -10000;
    int bestMove[4] = {-1, -1, -1, -1};

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (game->board[i][j] != '.' && game->whiteToMove) {
                for (int x = 0; x < SIZE; x++) {
                    for (int y = 0; y < SIZE; y++) {
                        if (isValidMove(i, j, x, y, game)) {
                            char capturedPiece = game->board[x][y];
                            makeMove(i, j, x, y, game);
                            int moveVal = minimax(game, 3, false);
                            undoMove(i, j, x, y, game, capturedPiece);

                            if (moveVal > bestVal) {
                                bestVal = moveVal;
                                bestMove[0] = i;
                                bestMove[1] = j;
                                bestMove[2] = x;
                                bestMove[3] = y;
                            }
                        }
                    }
                }
            }
        }
    }

    if (bestMove[0] != -1) {
        makeMove(bestMove[0], bestMove[1], bestMove[2], bestMove[3], game);
        game->whiteToMove = !game->whiteToMove; // Switch turn
    }
}

int main() {
    GameState game;
    initializeBoard(&game);
    
    while (1) {
        printBoard(&game);
        if (game.whiteToMove) {
            findBestMove(&game);
        } else {
            // Add human player input
            // For simplicity we can skip this or provide some input mechanism
        }
    }
    
    return 0;
}