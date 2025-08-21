//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define SIZE 8

typedef struct {
    char board[SIZE][SIZE];
} CheckersGame;

void initializeBoard(CheckersGame *game) {
    char pieces[3] = {' ', 'x', 'o'};
    
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            if ((row % 2 == 0 && col % 2 == 1) || (row % 2 == 1 && col % 2 == 0)) {
                game->board[row][col] = pieces[0]; // Empty spaces
            } else if (row < 3) {
                game->board[row][col] = pieces[1]; // Player 1 pieces
            } else if (row > 4) {
                game->board[row][col] = pieces[2]; // Player 2 pieces
            } else {
                game->board[row][col] = pieces[0]; // Empty spaces
            }
        }
    }
}

void printBoard(CheckersGame *game) {
    printf("\n  0 1 2 3 4 5 6 7\n");
    for (int row = 0; row < SIZE; row++) {
        printf("%d ", row);
        for (int col = 0; col < SIZE; col++) {
            printf("%c ", game->board[row][col]);
        }
        printf("\n");
    }
}

bool isValidMove(CheckersGame *game, int startX, int startY, int endX, int endY, char player) {
    char opponent = (player == 'x') ? 'o' : 'x';

    if (endX < 0 || endX >= SIZE || endY < 0 || endY >= SIZE) return false;

    if (game->board[startX][startY] != player || game->board[endX][endY] != ' ') return false;

    int deltaX = endX - startX;
    int deltaY = endY - startY;

    if (abs(deltaX) == 1 && abs(deltaY) == 1) {
        return true; // Normal move
    } else if (abs(deltaX) == 2 && abs(deltaY) == 2) {
        int midX = (startX + endX) / 2;
        int midY = (startY + endY) / 2;
        return game->board[midX][midY] == opponent; // Capture move
    }

    return false;
}

void makeMove(CheckersGame *game, int startX, int startY, int endX, int endY, char player) {
    game->board[endX][endY] = player;
    game->board[startX][startY] = ' ';

    // Handle capture
    if (abs(endX - startX) == 2) {
        int midX = (startX + endX) / 2;
        int midY = (startY + endY) / 2;
        game->board[midX][midY] = ' ';
    }
}

bool isWinner(CheckersGame *game, char player) {
    char opponent = (player == 'x') ? 'o' : 'x';
    bool foundOpponent = false;

    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            if (game->board[row][col] == opponent) {
                foundOpponent = true;
                break;
            }
        }
    }
    return !foundOpponent;
}

int main() {
    CheckersGame game;
    initializeBoard(&game);
    char currentPlayer = 'x';
    
    printf("Sherlock Holmes presents the game of Checkers.\n");

    while (true) {
        printBoard(&game);
        printf("Player %c, enter your move as 'startX startY endX endY': ", currentPlayer);
        
        int startX, startY, endX, endY;
        if (scanf("%d %d %d %d", &startX, &startY, &endX, &endY) != 4) {
            break; // Exit on invalid input
        }

        if (isValidMove(&game, startX, startY, endX, endY, currentPlayer)) {
            makeMove(&game, startX, startY, endX, endY, currentPlayer);
            if (isWinner(&game, currentPlayer)) {
                printBoard(&game);
                printf("Player %c wins!\n", currentPlayer);
                break;
            }
            currentPlayer = (currentPlayer == 'x') ? 'o' : 'x'; // Switch player
        } else {
            printf("Invalid move! Try again.\n");
        }
    }
    
    printf("Thank you for experiencing the game of Checkers!\n");
    return 0;
}