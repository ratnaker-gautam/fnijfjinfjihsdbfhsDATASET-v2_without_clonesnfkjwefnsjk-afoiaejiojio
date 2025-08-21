//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
    int turn; // 1 for White, -1 for Black
} GameState;

void initializeBoard(GameState* game) {
    char initial[BOARD_SIZE][BOARD_SIZE] = {
        {'r', 'n', 'b', 'q', 'k', 'b', 'n', 'r'},
        {'p', 'p', 'p', 'p', 'p', 'p', 'p', 'p'},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
        {'P', 'P', 'P', 'P', 'P', 'P', 'P', 'P'},
        {'R', 'N', 'B', 'Q', 'K', 'B', 'N', 'R'}
    };
    
    memcpy(game->board, initial, sizeof(game->board));
    game->turn = 1; // White starts first
}

void printBoard(const GameState* game) {
    printf("  a b c d e f g h\n");
    printf(" +----------------+\n");
    for (int row = 0; row < BOARD_SIZE; row++) {
        printf("%d|", 8 - row);
        for (int col = 0; col < BOARD_SIZE; col++) {
            printf("%c ", game->board[row][col]);
        }
        printf("|\n");
    }
    printf(" +----------------+\n");
}

int isValidMove(const GameState* game, const char* move) {
    // Simple validation: Check if the move string has 4 characters
    if (strlen(move) != 4) {
        return 0;
    }
    return 1;
}

void applyMove(GameState* game, const char* move) {
    int start_row = 8 - (move[1] - '0');
    int start_col = move[0] - 'a';
    int end_row = 8 - (move[3] - '0');
    int end_col = move[2] - 'a';

    // Move the piece
    game->board[end_row][end_col] = game->board[start_row][start_col];
    game->board[start_row][start_col] = ' ';
}

void swapTurn(GameState* game) {
    game->turn *= -1;
}

void getMove(char* buffer) {
    printf("Enter your move (e.g. e2e4): ");
    fgets(buffer, 100, stdin);
    buffer[strcspn(buffer, "\n")] = 0; // Remove newline character
}

void startGame() {
    GameState game;
    initializeBoard(&game);
    char move[100];

    while (1) {
        printBoard(&game);
        getMove(move);
        
        if (isValidMove(&game, move)) {
            applyMove(&game, move);
            swapTurn(&game);
        } else {
            printf("Invalid move. Try again.\n");
        }
    }
}

int main() {
    startGame();
    return 0;
}