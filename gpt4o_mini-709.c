//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define SIZE 8

typedef enum { EMPTY, PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING } Piece;
typedef enum { WHITE, BLACK } Color;

typedef struct {
    Piece board[SIZE][SIZE];
    Color turn;
} GameState;

// Function prototypes
void initializeGame(GameState *game);
void printBoard(const GameState *game);
bool movePiece(GameState *game, int startX, int startY, int endX, int endY);
bool isMoveValid(GameState *game, int startX, int startY, int endX, int endY);
bool isCheck(const GameState *game);
int evaluateBoard(const GameState *game);
int minimax(GameState *game, int depth, bool maximizing);
void copyGameState(const GameState *src, GameState *dest);
bool isGameOver(const GameState *game);

int main() {
    GameState game;
    initializeGame(&game);
    
    while (!isGameOver(&game)) {
        printBoard(&game);
        
        if (game.turn == WHITE) {
            printf("White's turn:\n");
            int bestScore = -1000;
            int bestMove[4] = {-1, -1, -1, -1};

            for (int x = 0; x < SIZE; x++) {
                for (int y = 0; y < SIZE; y++) {
                    for (int newX = 0; newX < SIZE; newX++) {
                        for (int newY = 0; newY < SIZE; newY++) {
                            if (isMoveValid(&game, x, y, newX, newY)) {
                                GameState newGame;
                                copyGameState(&game, &newGame);
                                movePiece(&newGame, x, y, newX, newY);
                                int score = minimax(&newGame, 4, false);
                                if (score > bestScore) {
                                    bestScore = score;
                                    bestMove[0] = x;
                                    bestMove[1] = y;
                                    bestMove[2] = newX;
                                    bestMove[3] = newY;
                                }
                            }
                        }
                    }
                }
            }

            movePiece(&game, bestMove[0], bestMove[1], bestMove[2], bestMove[3]);
        } else {
            printf("Black's turn:\n");
            // Assume a random move for simplicity
            // In an actual implementation, you could add AI for Black as well
        }

        game.turn = (game.turn == WHITE) ? BLACK : WHITE;
    }
    
    printBoard(&game);
    printf("Game over!\n");
    
    return 0;
}

void initializeGame(GameState *game) {
    memset(game->board, EMPTY, sizeof(game->board));
  
    // Initialize white pieces
    game->board[0][0] = game->board[0][7] = ROOK;
    game->board[0][1] = game->board[0][6] = KNIGHT;
    game->board[0][2] = game->board[0][5] = BISHOP;
    game->board[0][3] = QUEEN;
    game->board[0][4] = KING;
    for (int i = 0; i < SIZE; i++) {
        game->board[1][i] = PAWN;
    }

    // Initialize black pieces
    game->board[7][0] = game->board[7][7] = ROOK;
    game->board[7][1] = game->board[7][6] = KNIGHT;
    game->board[7][2] = game->board[7][5] = BISHOP;
    game->board[7][3] = QUEEN;
    game->board[7][4] = KING;
    for (int i = 0; i < SIZE; i++) {
        game->board[6][i] = PAWN;
    }

    game->turn = WHITE;
}

void printBoard(const GameState *game) {
    for (int y = SIZE - 1; y >= 0; y--) {
        for (int x = 0; x < SIZE; x++) {
            switch (game->board[y][x]) {
                case EMPTY: printf(". "); break;
                case PAWN: printf("P "); break;
                case KNIGHT: printf("N "); break;
                case BISHOP: printf("B "); break;
                case ROOK: printf("R "); break;
                case QUEEN: printf("Q "); break;
                case KING: printf("K "); break;
            }
        }
        printf("\n");
    }
    printf("\n");
}

bool movePiece(GameState *game, int startX, int startY, int endX, int endY) {
    game->board[endY][endX] = game->board[startY][startX];
    game->board[startY][startX] = EMPTY;
    return true;
}

bool isMoveValid(GameState *game, int startX, int startY, int endX, int endY) {
    // Simplified move validation logic
    if (startX < 0 || startX >= SIZE || startY < 0 || startY >= SIZE ||
        endX < 0 || endX >= SIZE || endY < 0 || endY >= SIZE) {
        return false;
    }
    if (game->board[startY][startX] == EMPTY) return false;

    // For simplicity, any non-occupied destination is valid
    if (game->board[endY][endX] == EMPTY) return true;
   
    // Add logic for specific piece rules and captures here
    return false; 
}

bool isGameOver(const GameState *game) {
    // Placeholder: Assume game is not over for simplicity
    return false;
}

int evaluateBoard(const GameState *game) {
    // Placeholder: Simple heuristic for board evaluation
    return 0;
}

int minimax(GameState *game, int depth, bool maximizing) {
    if (isGameOver(game)) return evaluateBoard(game);

    if (maximizing) {
        int bestScore = -1000;
        for (int x = 0; x < SIZE; x++) {
            for (int y = 0; y < SIZE; y++) {
                for (int newX = 0; newX < SIZE; newX++) {
                    for (int newY = 0; newY < SIZE; newY++) {
                        if (isMoveValid(game, x, y, newX, newY)) {
                            GameState newGame;
                            copyGameState(game, &newGame);
                            movePiece(&newGame, x, y, newX, newY);
                            int score = minimax(&newGame, depth - 1, false);
                            bestScore = (score > bestScore) ? score : bestScore;
                        }
                    }
                }
            }
        }
        return bestScore;
    } else {
        int bestScore = 1000;
        for (int x = 0; x < SIZE; x++) {
            for (int y = 0; y < SIZE; y++) {
                for (int newX = 0; newX < SIZE; newX++) {
                    for (int newY = 0; newY < SIZE; newY++) {
                        if (isMoveValid(game, x, y, newX, newY)) {
                            GameState newGame;
                            copyGameState(game, &newGame);
                            movePiece(&newGame, x, y, newX, newY);
                            int score = minimax(&newGame, depth - 1, true);
                            bestScore = (score < bestScore) ? score : bestScore;
                        }
                    }
                }
            }
        }
        return bestScore;
    }
}

void copyGameState(const GameState *src, GameState *dest) {
    memcpy(dest, src, sizeof(GameState));
}