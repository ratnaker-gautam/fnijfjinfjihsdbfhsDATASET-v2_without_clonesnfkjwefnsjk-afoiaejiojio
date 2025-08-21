//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define EMPTY 0
#define WHITE_PAWN 1
#define BLACK_PAWN -1
#define SIZE 8

typedef struct {
    int board[SIZE][SIZE];
    bool isWhiteTurn;
} GameState;

void initializeBoard(GameState *game) {
    // Initialize empty board
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            game->board[i][j] = EMPTY;
        }
    }
    // Set up pawns
    for (int j = 0; j < SIZE; j++) {
        game->board[1][j] = WHITE_PAWN;
        game->board[6][j] = BLACK_PAWN;
    }
    game->isWhiteTurn = true;
}

void printBoard(GameState *game) {
    for (int i = SIZE - 1; i >= 0; i--) {
        for (int j = 0; j < SIZE; j++) {
            switch(game->board[i][j]) {
                case WHITE_PAWN: printf("P "); break;
                case BLACK_PAWN: printf("p "); break;
                default: printf(". ");
            }
        }
        printf("\n");
    }
    printf("\n");
}

bool isMoveValid(GameState *game, int startX, int startY, int destX, int destY) {
    if (destX < 0 || destX >= SIZE || destY < 0 || destY >= SIZE)
        return false;

    int piece = game->board[startX][startY];
    if ((piece == WHITE_PAWN && game->isWhiteTurn) || (piece == BLACK_PAWN && !game->isWhiteTurn)) {
        if (destX == startX + (piece == WHITE_PAWN ? 1 : -1) && startY == destY && 
            game->board[destX][destY] == EMPTY) {
            return true;
        }
    }
    return false;
}

void makeMove(GameState *game, int startX, int startY, int destX, int destY) {
    game->board[destX][destY] = game->board[startX][startY];
    game->board[startX][startY] = EMPTY;
    game->isWhiteTurn = !game->isWhiteTurn;
}

int evaluateBoard(GameState *game) {
    int score = 0;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            score += game->board[i][j];
        }
    }
    return score;
}

int minimax(GameState *game, int depth, bool maximizingPlayer) {
    if (depth == 0) 
        return evaluateBoard(game);
    
    if (maximizingPlayer) {
        int maxEval = -10000;
        for (int x = 0; x < SIZE; x++) {
            for (int y = 0; y < SIZE; y++) {
                if (game->board[x][y] == WHITE_PAWN) {
                    for (int dx = 1; dx <= 2; dx++) {
                        if (isMoveValid(game, x, y, x + dx, y)) {
                            GameState newGame = *game;
                            makeMove(&newGame, x, y, x + dx, y);
                            int eval = minimax(&newGame, depth - 1, false);
                            maxEval = (eval > maxEval) ? eval : maxEval;
                        }
                    }
                }
            }
        }
        return maxEval;
    } else {
        int minEval = 10000;
        for (int x = 0; x < SIZE; x++) {
            for (int y = 0; y < SIZE; y++) {
                if (game->board[x][y] == BLACK_PAWN) {
                    for (int dx = -2; dx <= -1; dx++) {
                        if (isMoveValid(game, x, y, x + dx, y)) {
                            GameState newGame = *game;
                            makeMove(&newGame, x, y, x + dx, y);
                            int eval = minimax(&newGame, depth - 1, true);
                            minEval = (eval < minEval) ? eval : minEval;
                        }
                    }
                }
            }
        }
        return minEval;
    }
}

void aiMove(GameState *game) {
    int bestScore = -10000;
    int bestX = -1, bestY = -1, bestDestX = -1, bestDestY = -1;
    for (int x = 0; x < SIZE; x++) {
        for (int y = 0; y < SIZE; y++) {
            if (game->board[x][y] == WHITE_PAWN) {
                for (int dx = 1; dx <= 2; dx++) {
                    if (isMoveValid(game, x, y, x + dx, y)) {
                        GameState newGame = *game;
                        makeMove(&newGame, x, y, x + dx, y);
                        int score = minimax(&newGame, 3, false);
                        if (score > bestScore) {
                            bestScore = score;
                            bestX = x;
                            bestY = y;
                            bestDestX = x + dx;
                            bestDestY = y;
                        }
                    }
                }
            }
        }
    }
    if (bestX != -1) {
        makeMove(game, bestX, bestY, bestDestX, bestDestY);
    }
}

int main() {
    GameState game;
    initializeBoard(&game);
    
    while (true) {
        printBoard(&game);
        if (game.isWhiteTurn) {
            printf("White's turn (AI)\n");
            aiMove(&game);
        } else {
            printf("Black's turn (manual)\n");
            int startX, startY, destX, destY;
            printf("Enter move (startX startY destX destY): ");
            scanf("%d %d %d %d", &startX, &startY, &destX, &destY);
            if (isMoveValid(&game, startX, startY, destX, destY)) {
                makeMove(&game, startX, startY, destX, destY);
            } else {
                printf("Invalid move!\n");
            }
        }
    }
    return 0;
}