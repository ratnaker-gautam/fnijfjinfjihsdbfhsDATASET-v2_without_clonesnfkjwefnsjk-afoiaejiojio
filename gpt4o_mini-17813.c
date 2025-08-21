//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define SIZE 3

// Enum to represent the game's status
typedef enum {
    EMPTY, PLAYER_X, PLAYER_O
} Cell;

typedef struct {
    Cell board[SIZE][SIZE];
    Cell currentPlayer;
} GameState;

// Function prototypes
void initializeGame(GameState *game);
void printBoard(const GameState *game);
bool isBoardFull(const GameState *game);
bool checkWinner(const GameState *game, Cell player);
void playerMove(GameState *game);
void aiMove(GameState *game);
int minimax(GameState *game, int depth, bool isMaximizing);
int findBestMove(GameState *game);
void switchPlayer(GameState *game);

int main() {
    GameState game;
    initializeGame(&game);

    while (true) {
        printBoard(&game);
        
        if (game.currentPlayer == PLAYER_X) {
            playerMove(&game);
        } else {
            aiMove(&game);
        }

        if (checkWinner(&game, game.currentPlayer)) {
            printBoard(&game);
            printf("Player %c wins!\n", game.currentPlayer == PLAYER_X ? 'X' : 'O');
            break;
        }

        if (isBoardFull(&game)) {
            printBoard(&game);
            printf("It's a draw!\n");
            break;
        }

        switchPlayer(&game);
    }

    return 0;
}

// Initialize the game state
void initializeGame(GameState *game) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            game->board[i][j] = EMPTY;
        }
    }
    game->currentPlayer = PLAYER_X; // Player X starts first
}

// Print the game board
void printBoard(const GameState *game) {
    printf("\nCurrent Board:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            char display = '.';
            if (game->board[i][j] == PLAYER_X) display = 'X';
            else if (game->board[i][j] == PLAYER_O) display = 'O';
            printf(" %c ", display);
        }
        printf("\n");
    }
}

// Check if the board is full
bool isBoardFull(const GameState *game) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (game->board[i][j] == EMPTY) return false;
        }
    }
    return true;
}

// Check if a player has won
bool checkWinner(const GameState *game, Cell player) {
    for (int i = 0; i < SIZE; i++) {
        // Check rows and columns
        if ((game->board[i][0] == player && game->board[i][1] == player && game->board[i][2] == player) ||
            (game->board[0][i] == player && game->board[1][i] == player && game->board[2][i] == player)) {
            return true;
        }
    }
    // Check diagonals
    if ((game->board[0][0] == player && game->board[1][1] == player && game->board[2][2] == player) ||
        (game->board[0][2] == player && game->board[1][1] == player && game->board[2][0] == player)) {
        return true;
    }
    return false;
}

// Player's move
void playerMove(GameState *game) {
    int row, col;
    while (true) {
        printf("Player X, enter your move (row and column): ");
        scanf("%d %d", &row, &col);
        if (row < 0 || row >= SIZE || col < 0 || col >= SIZE || game->board[row][col] != EMPTY) {
            printf("Invalid move. Try again.\n");
        } else {
            game->board[row][col] = PLAYER_X;
            break;
        }
    }
}

// AI's move using Minimax algorithm
void aiMove(GameState *game) {
    int bestMove = findBestMove(game);
    game->board[bestMove / SIZE][bestMove % SIZE] = PLAYER_O;
    printf("AI (O) made a move at position: %d\n", bestMove);
}

// Minimax algorithm implementation
int minimax(GameState *game, int depth, bool isMaximizing) {
    if (checkWinner(game, PLAYER_X)) return -1; // Player X wins
    if (checkWinner(game, PLAYER_O)) return 1;  // Player O wins
    if (isBoardFull(game)) return 0;             // Draw

    if (isMaximizing) {
        int bestScore = -1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (game->board[i][j] == EMPTY) {
                    game->board[i][j] = PLAYER_O;
                    int score = minimax(game, depth + 1, false);
                    game->board[i][j] = EMPTY; // Undo
                    if (score > bestScore) bestScore = score;
                }
            }
        }
        return bestScore;
    } else {
        int bestScore = 1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (game->board[i][j] == EMPTY) {
                    game->board[i][j] = PLAYER_X;
                    int score = minimax(game, depth + 1, true);
                    game->board[i][j] = EMPTY; // Undo
                    if (score < bestScore) bestScore = score;
                }
            }
        }
        return bestScore;
    }
}

// Find the best move for the AI
int findBestMove(GameState *game) {
    int bestValue = -1000;
    int bestMove = -1;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (game->board[i][j] == EMPTY) {
                game->board[i][j] = PLAYER_O;
                int moveValue = minimax(game, 0, false);
                game->board[i][j] = EMPTY; // Undo move
                if (moveValue > bestValue) {
                    bestMove = i * SIZE + j;
                    bestValue = moveValue;
                }
            }
        }
    }
    return bestMove;
}

// Switch player turns
void switchPlayer(GameState *game) {
    game->currentPlayer = (game->currentPlayer == PLAYER_X) ? PLAYER_O : PLAYER_X;
}