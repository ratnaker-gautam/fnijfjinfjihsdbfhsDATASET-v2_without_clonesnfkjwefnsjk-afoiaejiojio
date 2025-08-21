//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_SIZE 10 // Maximum dimensions for the checkerboard

typedef struct {
    char board[MAX_SIZE][MAX_SIZE];
    int size;
    char player1, player2;
} Game;

void initializeBoard(Game *game);
void printBoard(Game *game);
bool isValidMove(Game *game, int srcRow, int srcCol, int destRow, int destCol);
bool movePiece(Game *game, int srcRow, int srcCol, int destRow, int destCol);
bool isGameOver(Game *game);
void playGame(Game *game);
void swapPlayers(char *player1, char *player2);

int main() {
    Game game;
    game.size = 8; // Default to 8x8 board
    game.player1 = 'X'; // Player 1 token
    game.player2 = 'O'; // Player 2 token

    initializeBoard(&game);
    playGame(&game);

    return 0;
}

void initializeBoard(Game *game) {
    for (int row = 0; row < game->size; row++) {
        for (int col = 0; col < game->size; col++) {
            if ((row + col) % 2 != 0) {
                if (row < 3) {
                    game->board[row][col] = game->player1; // Player 1 pieces
                } else if (row > 4) {
                    game->board[row][col] = game->player2; // Player 2 pieces
                } else {
                    game->board[row][col] = ' '; // Empty
                }
            } else {
                game->board[row][col] = ' '; // Empty squares
            }
        }
    }
}

void printBoard(Game *game) {
    printf("  ");
    for (int i = 0; i < game->size; i++) {
        printf("%d ", i);
    }
    printf("\n");
    
    for (int row = 0; row < game->size; row++) {
        printf("%d ", row);
        for (int col = 0; col < game->size; col++) {
            printf("%c ", game->board[row][col]);
        }
        printf("\n");
    }
}

bool isValidMove(Game *game, int srcRow, int srcCol, int destRow, int destCol) {
    if (destRow < 0 || destRow >= game->size || destCol < 0 || destCol >= game->size) {
        return false; // Out of bounds
    }
    if (game->board[destRow][destCol] != ' ') {
        return false; // Destination isn't empty
    }
    if ((abs(destRow - srcRow) == 1 && abs(destCol - srcCol) == 1) || // Normal move
        (abs(destRow - srcRow) == 2 && abs(destCol - srcCol) == 2 && 
         game->board[(srcRow + destRow) / 2][(srcCol + destCol) / 2] != ' ')) { // Capture
        return true;
    }
    return false; // Invalid move
}

bool movePiece(Game *game, int srcRow, int srcCol, int destRow, int destCol) {
    if (isValidMove(game, srcRow, srcCol, destRow, destCol)) {
        game->board[destRow][destCol] = game->board[srcRow][srcCol];
        game->board[srcRow][srcCol] = ' ';
        // Capture logic
        if (abs(destRow - srcRow) == 2 && abs(destCol - srcCol) == 2) {
            game->board[(srcRow + destRow) / 2][(srcCol + destCol) / 2] = ' ';
        }
        return true;
    }
    return false;
}

bool isGameOver(Game *game) {
    int player1Count = 0, player2Count = 0;
    for (int row = 0; row < game->size; row++) {
        for (int col = 0; col < game->size; col++) {
            if (game->board[row][col] == game->player1) player1Count++;
            if (game->board[row][col] == game->player2) player2Count++;
        }
    }
    return (player1Count == 0 || player2Count == 0);
}

void playGame(Game *game) {
    int currentPlayer = 1;
    while (!isGameOver(game)) {
        printBoard(game);
        
        int srcRow, srcCol, destRow, destCol;
        printf("Player %d (%c), Enter move (srcRow srcCol destRow destCol): ", currentPlayer, currentPlayer == 1 ? game->player1 : game->player2);
        scanf("%d %d %d %d", &srcRow, &srcCol, &destRow, &destCol);
        
        if (movePiece(game, srcRow, srcCol, destRow, destCol)) {
            currentPlayer = (currentPlayer == 1) ? 2 : 1; // Switch player
        } else {
            printf("Invalid move. Try again.\n");
        }
    }
    printf("Game Over\n");
}