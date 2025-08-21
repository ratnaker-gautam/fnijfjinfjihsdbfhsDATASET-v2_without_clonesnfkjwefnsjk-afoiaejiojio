//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define SIZE 3

typedef enum { EMPTY, PLAYER_X, PLAYER_O } Player;
typedef struct {
    Player board[SIZE][SIZE];
} GameState;

// Function declarations
void initializeGame(GameState *game);
void printBoard(const GameState *game);
bool isWin(const GameState *game, Player player);
bool isDraw(const GameState *game);
void playerMove(GameState *game);
void aiMove(GameState *game);
int minimax(GameState *game, bool isMaximizing);
int findBestMove(GameState *game);
void playGame();

int main() {
    playGame();
    return 0;
}

void playGame() {
    GameState game;
    initializeGame(&game);
    
    while (true) {
        printBoard(&game);
        
        playerMove(&game);
        if (isWin(&game, PLAYER_X)) {
            printBoard(&game);
            printf("Player X wins!\n");
            break;
        }
        
        if (isDraw(&game)) {
            printBoard(&game);
            printf("It's a draw!\n");
            break;
        }

        aiMove(&game);
        if (isWin(&game, PLAYER_O)) {
            printBoard(&game);
            printf("Player O wins!\n");
            break;
        }
        
        if (isDraw(&game)) {
            printBoard(&game);
            printf("It's a draw!\n");
            break;
        }
    }
}

void initializeGame(GameState *game) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            game->board[i][j] = EMPTY;
        }
    }
}

void printBoard(const GameState *game) {
    printf("\nCurrent Board:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            char displayChar = ' ';
            if (game->board[i][j] == PLAYER_X) {
                displayChar = 'X';
            } else if (game->board[i][j] == PLAYER_O) {
                displayChar = 'O';
            }
            printf("%c ", displayChar);
        }
        printf("\n");
    }
}

bool isWin(const GameState *game, Player player) {
    for (int i = 0; i < SIZE; i++) {
        if ((game->board[i][0] == player && game->board[i][1] == player && game->board[i][2] == player) ||
            (game->board[0][i] == player && game->board[1][i] == player && game->board[2][i] == player)) {
            return true;
        }
    }
    
    if ((game->board[0][0] == player && game->board[1][1] == player && game->board[2][2] == player) ||
        (game->board[0][2] == player && game->board[1][1] == player && game->board[2][0] == player)) {
        return true;
    }
    
    return false;
}

bool isDraw(const GameState *game) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (game->board[i][j] == EMPTY) {
                return false;
            }
        }
    }
    return true;
}

void playerMove(GameState *game) {
    int row, col;
    while (true) {
        printf("Enter row and column (0, 1, or 2) for Player X: ");
        scanf("%d %d", &row, &col);
        if (row >= 0 && row < SIZE && col >= 0 && col < SIZE && game->board[row][col] == EMPTY) {
            game->board[row][col] = PLAYER_X;
            break;
        } else {
            printf("Invalid move. Try again.\n");
        }
    }
}

void aiMove(GameState *game) {
    int bestMove = findBestMove(game);
    game->board[bestMove / SIZE][bestMove % SIZE] = PLAYER_O;
}

int findBestMove(GameState *game) {
    int bestValue = -1000;
    int bestMove = -1;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (game->board[i][j] == EMPTY) {
                game->board[i][j] = PLAYER_O;
                int moveValue = minimax(game, false);
                game->board[i][j] = EMPTY;
                if (moveValue > bestValue) {
                    bestMove = i * SIZE + j;
                    bestValue = moveValue;
                }
            }
        }
    }
    return bestMove;
}

int minimax(GameState *game, bool isMaximizing) {
    if (isWin(game, PLAYER_O)) return 10;
    if (isWin(game, PLAYER_X)) return -10;
    if (isDraw(game)) return 0;

    if (isMaximizing) {
        int bestValue = -1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (game->board[i][j] == EMPTY) {
                    game->board[i][j] = PLAYER_O;
                    bestValue = fmax(bestValue, minimax(game, false));
                    game->board[i][j] = EMPTY;
                }
            }
        }
        return bestValue;
    } else {
        int bestValue = 1000;
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (game->board[i][j] == EMPTY) {
                    game->board[i][j] = PLAYER_X;
                    bestValue = fmin(bestValue, minimax(game, true));
                    game->board[i][j] = EMPTY;
                }
            }
        }
        return bestValue;
    }
}