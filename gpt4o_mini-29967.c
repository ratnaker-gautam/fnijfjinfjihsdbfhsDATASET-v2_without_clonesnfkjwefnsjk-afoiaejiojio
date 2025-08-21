//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define BOARD_SIZE 8

typedef enum { EMPTY, PLAYER1, PLAYER2 } Piece;

typedef struct {
    Piece board[BOARD_SIZE][BOARD_SIZE];
    int currentPlayer;
} GameState;

void initializeBoard(GameState *game) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 1) {
                if (i < 3) {
                    game->board[i][j] = PLAYER1;
                } else if (i > 4) {
                    game->board[i][j] = PLAYER2;
                } else {
                    game->board[i][j] = EMPTY;
                }
            } else {
                game->board[i][j] = EMPTY;
            }
        }
    }
}

void printBoard(GameState *game) {
    printf("\n  0 1 2 3 4 5 6 7\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (game->board[i][j] == EMPTY) {
                printf(". ");
            } else if (game->board[i][j] == PLAYER1) {
                printf("X ");
            } else {
                printf("O ");
            }
        }
        printf("\n");
    }
    printf("\n");
}

bool isValidMove(GameState *game, int fromRow, int fromCol, int toRow, int toCol) {
    if (toRow < 0 || toRow >= BOARD_SIZE || toCol < 0 || toCol >= BOARD_SIZE) {
        return false;
    }
    if (game->board[toRow][toCol] != EMPTY) {
        return false;
    }
    if (game->board[fromRow][fromCol] == EMPTY || game->board[fromRow][fromCol] != (Piece)game->currentPlayer) {
        return false;
    }
    return true;
}

void switchPlayer(GameState *game) {
    game->currentPlayer = (game->currentPlayer == 1) ? 2 : 1;
}

void takeTurn(GameState *game) {
    int fromRow, fromCol, toRow, toCol;
    printf("Player %d's turn. Enter move (fromRow fromCol toRow toCol): ", game->currentPlayer);
    scanf("%d %d %d %d", &fromRow, &fromCol, &toRow, &toCol);
    
    if (isValidMove(game, fromRow, fromCol, toRow, toCol)) {
        game->board[toRow][toCol] = game->board[fromRow][fromCol];
        game->board[fromRow][fromCol] = EMPTY;
    } else {
        printf("Invalid move! Please try again.\n");
        takeTurn(game); // Allow retry for invalid move
    }
}

int main() {
    GameState game;
    game.currentPlayer = 1; // Player 1 starts
    initializeBoard(&game);
    
    while (true) {
        printBoard(&game);
        takeTurn(&game);
        switchPlayer(&game);
    }
    
    return 0;
}