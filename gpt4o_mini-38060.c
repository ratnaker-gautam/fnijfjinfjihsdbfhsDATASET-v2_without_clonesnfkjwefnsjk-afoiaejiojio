//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>

#define SIZE 8

typedef struct {
    char board[SIZE][SIZE];
} CheckerGame;

void initializeBoard(CheckerGame* game) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if ((i + j) % 2 != 0) {
                if (i < 3) {
                    game->board[i][j] = 'B';  // Black pieces
                } else if (i > 4) {
                    game->board[i][j] = 'R';  // Red pieces
                } else {
                    game->board[i][j] = '.';  // Empty square
                }
            } else {
                game->board[i][j] = ' ';      // Invalid position for checkers
            }
        }
    }
}

void printBoard(CheckerGame* game) {
    printf("  0 1 2 3 4 5 6 7\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", i);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", game->board[i][j]);
        }
        printf("\n");
    }
}

int isValidMove(int startX, int startY, int endX, int endY, char player, CheckerGame* game) {
    if (endX < 0 || endX >= SIZE || endY < 0 || endY >= SIZE) return 0; // Out of bounds
    if (game->board[endX][endY] != '.') return 0; // Target square must be empty
    if ((player == 'R' && startX >= endX) || (player == 'B' && startX <= endX)) return 0; // Wrong direction

    if ((abs(startX - endX) == 1 && abs(startY - endY) == 1) ||
        (abs(startX - endX) == 2 && abs(startY - endY) == 2 && 
         game->board[(startX + endX) / 2][(startY + endY) / 2] != '.' && 
         game->board[(startX + endX) / 2][(startY + endY) / 2] != player)) {
        return 1;
    }
    return 0;
}

void makeMove(CheckerGame* game, int startX, int startY, int endX, int endY) {
    char player = game->board[startX][startY];
    game->board[endX][endY] = player;
    game->board[startX][startY] = '.';

    if (abs(startX - endX) == 2) {
        int midX = (startX + endX) / 2;
        int midY = (startY + endY) / 2;
        game->board[midX][midY] = '.';  // Remove the captured piece
    }
}

int main() {
    CheckerGame game;
    initializeBoard(&game);
    int startX, startY, endX, endY;
    char currentPlayer = 'R';

    while (1) {
        printBoard(&game);
        printf("Player %c, enter move (startX startY endX endY): ", currentPlayer);
        scanf("%d %d %d %d", &startX, &startY, &endX, &endY);

        if (isValidMove(startX, startY, endX, endY, currentPlayer, &game)) {
            makeMove(&game, startX, startY, endX, endY);
            currentPlayer = (currentPlayer == 'R') ? 'B' : 'R'; // Switch players
        } else {
            printf("Invalid move! Try again.\n");
        }
    }

    return 0;
}