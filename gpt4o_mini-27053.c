//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 8
#define BLACK 'B'
#define RED 'R'
#define EMPTY ' '
#define PLAYER1 "Player 1 (B)"
#define PLAYER2 "Player 2 (R)"

typedef struct {
    char board[SIZE][SIZE];
    char currentPlayer;
} CheckersGame;

void initializeBoard(CheckersGame *game) {
    memset(game->board, 0, sizeof(game->board));
    
    // Place pieces for Player 1 (Black)
    for (int i = 0; i < 3; i++)
        for (int j = (i % 2); j < SIZE; j += 2)
            game->board[i][j] = BLACK;

    // Place pieces for Player 2 (Red)
    for (int i = 5; i < 8; i++)
        for (int j = (i % 2); j < SIZE; j += 2)
            game->board[i][j] = RED;

    game->currentPlayer = BLACK; // Start with Player 1
}

void printBoard(CheckersGame *game) {
    printf("\n  0 1 2 3 4 5 6 7\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", i);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", game->board[i][j] == 0 ? EMPTY : game->board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

int isValidMove(CheckersGame *game, int fromRow, int fromCol, int toRow, int toCol) {
    if (toRow < 0 || toRow >= SIZE || toCol < 0 || toCol >= SIZE) return 0; // Out of bounds
    if (game->board[toRow][toCol] != EMPTY) return 0; // Destination not empty

    int direction = (game->currentPlayer == BLACK) ? 1 : -1;
    if (toRow - fromRow == direction && abs(toCol - fromCol) == 1) return 1; // Simple Move
    if (toRow - fromRow == 2 * direction && abs(toCol - fromCol) == 2) {
        int jumpRow = (fromRow + toRow) / 2;
        int jumpCol = (fromCol + toCol) / 2;
        if (game->board[jumpRow][jumpCol] != game->currentPlayer && game->board[jumpRow][jumpCol] != EMPTY) return 1; // Jump Move
    }
    return 0;
}

void makeMove(CheckersGame *game, int fromRow, int fromCol, int toRow, int toCol) {
    game->board[toRow][toCol] = game->board[fromRow][fromCol]; // Move the piece
    game->board[fromRow][fromCol] = EMPTY; // Clear the original position

    // Handle Jump Move
    if (abs(toRow - fromRow) == 2) {
        int jumpRow = (fromRow + toRow) / 2;
        int jumpCol = (fromCol + toCol) / 2;
        game->board[jumpRow][jumpCol] = EMPTY; // Remove jumped piece
    }
    
    // Change turn
    game->currentPlayer = (game->currentPlayer == BLACK) ? RED : BLACK;
}

int isGameOver(CheckersGame *game) {
    int hasBlack = 0, hasRed = 0;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (game->board[i][j] == BLACK) hasBlack = 1;
            if (game->board[i][j] == RED) hasRed = 1;
        }
    }

    return !(hasBlack && hasRed); // If one player has no pieces left
}

int main() {
    CheckersGame game;
    initializeBoard(&game);
    
    while (!isGameOver(&game)) {
        printBoard(&game);
        printf("%s's turn. Enter move (fromRow fromCol toRow toCol): ", game.currentPlayer == BLACK ? PLAYER1 : PLAYER2);
        
        int fromRow, fromCol, toRow, toCol;
        scanf("%d %d %d %d", &fromRow, &fromCol, &toRow, &toCol);
        
        if (isValidMove(&game, fromRow, fromCol, toRow, toCol)) {
            makeMove(&game, fromRow, fromCol, toRow, toCol);
        } else {
            printf("Invalid move! Please try again.\n");
        }
    }
    
    printBoard(&game);
    printf("Game Over! %s wins!\n", game.currentPlayer == BLACK ? PLAYER2 : PLAYER1);

    return 0;
}