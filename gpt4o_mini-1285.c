//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>

#define SIZE 8
#define EMPTY ' '
#define PLAYER1 'X'
#define PLAYER2 'O'
#define PROMOTION 'K'

typedef struct {
    char board[SIZE][SIZE];
    char currentPlayer;
} Game;

// Function Declarations
void initializeGame(Game *game);
void printBoard(Game *game);
int movePiece(Game *game, int startX, int startY, int endX, int endY);
int isValidMove(Game *game, int startX, int startY, int endX, int endY);
void switchPlayer(Game *game);
int isInBounds(int x, int y);
int isGameOver(Game *game);

int main() {
    Game game;
    initializeGame(&game);
    
    while (!isGameOver(&game)) {
        printBoard(&game);
        printf("Player %c's turn. Enter your move (startX startY endX endY): ", game.currentPlayer);
        
        int startX, startY, endX, endY;
        scanf("%d %d %d %d", &startX, &startY, &endX, &endY);
        
        if (movePiece(&game, startX, startY, endX, endY) > 0) {
            switchPlayer(&game);
        } else {
            printf("Invalid move, try again.\n");
        }
    }

    printf("Game over! Player %c wins!\n", game.currentPlayer == PLAYER1 ? PLAYER2 : PLAYER1);
    return 0;
}

void initializeGame(Game *game) {
    game->currentPlayer = PLAYER1;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (i < 3 && (i + j) % 2 != 0) {
                game->board[i][j] = PLAYER1;
            } else if (i > 4 && (i + j) % 2 != 0) {
                game->board[i][j] = PLAYER2;
            } else {
                game->board[i][j] = EMPTY;
            }
        }
    }
}

void printBoard(Game *game) {
    printf("  0 1 2 3 4 5 6 7\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", i);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", game->board[i][j]);
        }
        printf("\n");
    }
}

int isInBounds(int x, int y) {
    return x >= 0 && x < SIZE && y >= 0 && y < SIZE;
}

int isValidMove(Game *game, int startX, int startY, int endX, int endY) {
    if (!isInBounds(startX, startY) || !isInBounds(endX, endY)) {
        return 0;
    }
    if (game->board[startX][startY] != game->currentPlayer) {
        return 0;
    }
    if (game->board[endX][endY] != EMPTY) {
        return 0;
    }
    // Enforce simple diagonal move
    if (abs(endX - startX) == 1 && abs(endY - startY) == 1) {
        return 1;
    }
    // Check for jumps
    if (abs(endX - startX) == 2 && abs(endY - startY) == 2) {
        int jumpedX = (startX + endX) / 2;
        int jumpedY = (startY + endY) / 2;
        return game->board[jumpedX][jumpedY] != EMPTY && 
               game->board[jumpedX][jumpedY] != game->currentPlayer;
    }
    return 0;
}

int movePiece(Game *game, int startX, int startY, int endX, int endY) {
    if (isValidMove(game, startX, startY, endX, endY)) {
        game->board[endX][endY] = game->board[startX][startY];
        game->board[startX][startY] = EMPTY;

        // Check if a piece is promoted
        if ((endX == 0 && game->currentPlayer == PLAYER1) || 
            (endX == SIZE - 1 && game->currentPlayer == PLAYER2)) {
            game->board[endX][endY] = PROMOTION;
        }

        // Handle jump if necessary
        if (abs(endX - startX) == 2 && abs(endY - startY) == 2) {
            int jumpedX = (startX + endX) / 2;
            int jumpedY = (startY + endY) / 2;
            game->board[jumpedX][jumpedY] = EMPTY; // Remove jumped piece
        }

        return 1; // Successful move
    }
    return 0; // Invalid move
}

void switchPlayer(Game *game) {
    game->currentPlayer = (game->currentPlayer == PLAYER1) ? PLAYER2 : PLAYER1;
}

int isGameOver(Game *game) {
    int player1Pieces = 0, player2Pieces = 0;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (game->board[i][j] == PLAYER1 || game->board[i][j] == PROMOTION) {
                player1Pieces++;
            } else if (game->board[i][j] == PLAYER2) {
                player2Pieces++;
            }
        }
    }
    return player1Pieces == 0 || player2Pieces == 0;
}