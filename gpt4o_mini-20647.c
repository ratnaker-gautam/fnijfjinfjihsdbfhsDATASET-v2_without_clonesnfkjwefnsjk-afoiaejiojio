//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <time.h>

#define SIZE 8
#define MAX_DEPTH 4

typedef struct {
    char board[SIZE][SIZE];
    char player; // 'W' for White, 'B' for Black
} GameState;

void initializeBoard(GameState *game) {
    memcpy(game->board, (char[SIZE][SIZE]) {
        {'R', 'N', 'B', 'Q', 'K', 'B', 'N', 'R'},
        {'P', 'P', 'P', 'P', 'P', 'P', 'P', 'P'},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {'p', 'p', 'p', 'p', 'p', 'p', 'p', 'p'},
        {'r', 'n', 'b', 'q', 'k', 'b', 'n', 'r'}
    }, sizeof(game->board));
    game->player = 'W';
}

void printBoard(const GameState *game) {
    printf("\n  a b c d e f g h\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", 8 - i);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", game->board[i][j]);
        }
        printf("\n");
    }
}

bool isMoveValid(GameState *game, int startX, int startY, int endX, int endY) {
    char piece = game->board[startX][startY];
    // Assume simple move validation (not comprehensive)
    if (piece == ' ') return false;
    if (piece >= 'A' && game->player == 'B') return false;
    if (piece <= 'Z' && game->player == 'W') return false;
    return true; // Add more checks based on the piece movement rules
}

void makeMove(GameState *game, int startX, int startY, int endX, int endY) {
    game->board[endX][endY] = game->board[startX][startY];
    game->board[startX][startY] = ' ';
    game->player = (game->player == 'W') ? 'B' : 'W';
}

int evaluateBoard(const GameState *game) {
    int score = 0;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            // Assign points for pieces (very simplistic evaluation)
            char piece = game->board[i][j];
            if (piece == 'P') score += 1;
            else if (piece == 'R') score += 5;
            else if (piece == 'N') score += 3;
            else if (piece == 'B') score += 3;
            else if (piece == 'Q') score += 9;
            else if (piece == 'K') score += 100;
            else if (piece == 'p') score -= 1;
            else if (piece == 'r') score -= 5;
            else if (piece == 'n') score -= 3;
            else if (piece == 'b') score -= 3;
            else if (piece == 'q') score -= 9;
            else if (piece == 'k') score -= 100;
        }
    }
    return score;
}

void getPossibleMoves(GameState *game, int x, int y, int moves[][2], int *count) {
    // Stub: Just return one possible move for demonstration
    if (game->board[x][y] != ' ') {
        moves[*count][0] = x; moves[*count][1] = y; // return current position
        (*count)++;
    }
}

// Simple min-max algorithm with depth pruning
int minimax(GameState *game, int depth, bool maximizingPlayer) {
    if (depth == 0) {
        return evaluateBoard(game);
    }

    int bestScore;
    if (maximizingPlayer) {
        bestScore = -100000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (game->board[i][j] != ' ') {
                    int moves[100][2], moveCount = 0;
                    getPossibleMoves(game, i, j, moves, &moveCount);
                    for (int k = 0; k < moveCount; k++) {
                        GameState copy = *game;
                        makeMove(&copy, i, j, moves[k][0], moves[k][1]);
                        int score = minimax(&copy, depth - 1, false);
                        bestScore = score > bestScore ? score : bestScore;
                    }
                }
            }
        }
    } else {
        bestScore = 100000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (game->board[i][j] != ' ') {
                    int moves[100][2], moveCount = 0;
                    getPossibleMoves(game, i, j, moves, &moveCount);
                    for (int k = 0; k < moveCount; k++) {
                        GameState copy = *game;
                        makeMove(&copy, i, j, moves[k][0], moves[k][1]);
                        int score = minimax(&copy, depth - 1, true);
                        bestScore = score < bestScore ? score : bestScore;
                    }
                }
            }
        }
    }
    return bestScore;
}

void aiMove(GameState *game) {
    int bestScore = -10000;
    int bestMove[4]; // startX, startY, endX, endY

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (game->board[i][j] != ' ') {
                int moves[100][2], moveCount = 0;
                getPossibleMoves(game, i, j, moves, &moveCount);
                
                for (int k = 0; k < moveCount; k++) {
                    GameState copy = *game;
                    makeMove(&copy, i, j, moves[k][0], moves[k][1]);
                    int score = minimax(&copy, MAX_DEPTH, false);
                    if (score > bestScore) {
                        bestScore = score;
                        bestMove[0] = i;
                        bestMove[1] = j;
                        bestMove[2] = moves[k][0];
                        bestMove[3] = moves[k][1];
                    }
                }
            }
        }
    }
    makeMove(game, bestMove[0], bestMove[1], bestMove[2], bestMove[3]);
}

int main() {
    GameState game;
    initializeBoard(&game);
    char input[5];

    while (true) {
        printBoard(&game);
        if (game.player == 'W') {
            printf("Your move (e.g., e2 e4): ");
            fgets(input, sizeof(input), stdin);

            int startX = 8 - (input[1] - '0');
            int startY = input[0] - 'a';
            int endX = 8 - (input[4] - '0');
            int endY = input[3] - 'a';

            if (isMoveValid(&game, startX, startY, endX, endY)) {
                makeMove(&game, startX, startY, endX, endY);
            } else {
                printf("Invalid move! Try again.\n");
            }
        } else {
            aiMove(&game);
            printf("AI moved.\n");
        }
    }

    return 0;
}