//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define SIZE 8

typedef struct {
    char board[SIZE][SIZE];
    bool playerOneTurn;
} GameState;

void initializeBoard(GameState *game) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if ((i + j) % 2 == 1) {
                if (i < 3) {
                    game->board[i][j] = 'B'; // Black pieces
                } else if (i > 4) {
                    game->board[i][j] = 'R'; // Red pieces
                } else {
                    game->board[i][j] = '.'; // Empty space
                }
            } else {
                game->board[i][j] = ' '; // Non-playable space
            }
        }
    }
    game->playerOneTurn = true;
}

void printBoard(GameState *game) {
    printf("\n");
    for (int i = SIZE - 1; i >= 0; i--) {
        printf("%d ", i);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", game->board[i][j]);
        }
        printf("\n");
    }
    printf("   0 1 2 3 4 5 6 7\n");
}

bool isValidMove(GameState *game, int x1, int y1, int x2, int y2) {
    if (x2 < 0 || x2 >= SIZE || y2 < 0 || y2 >= SIZE) return false; // Out of bounds
    if (game->board[x1][y1] == ' ' || game->board[x1][y1] == ' ') return false; // No piece to move
    if (game->playerOneTurn && game->board[x1][y1] != 'R') return false; // Wrong player
    if (!game->playerOneTurn && game->board[x1][y1] != 'B') return false; // Wrong player
    if (game->board[x2][y2] != ' ') return false; // Target square must be empty

    // Check for simple diagonal move (1 space)
    if (abs(x2 - x1) == 1 && abs(y2 - y1) == 1) {
        return true;
    }
    
    // Check for jump move (2 spaces)
    if (abs(x2 - x1) == 2 && abs(y2 - y1) == 2) {
        int jumpedX = (x1 + x2) / 2;
        int jumpedY = (y1 + y2) / 2;
        if ((game->playerOneTurn && game->board[jumpedX][jumpedY] == 'B') || 
            (!game->playerOneTurn && game->board[jumpedX][jumpedY] == 'R')) {
            return true; // Valid jump
        }
    }

    return false;
}

void makeMove(GameState *game, int x1, int y1, int x2, int y2) {
    game->board[x2][y2] = game->board[x1][y1]; // Move piece
    game->board[x1][y1] = ' '; // Empty the original space

    // Check for jumps
    if (abs(x2 - x1) == 2 && abs(y2 - y1) == 2) {
        int jumpedX = (x1 + x2) / 2;
        int jumpedY = (y1 + y2) / 2;
        game->board[jumpedX][jumpedY] = ' '; // Remove jumped piece
    }

    // Switch player turn
    game->playerOneTurn = !game->playerOneTurn;
}

bool isGameOver(GameState *game) {
    int countR = 0, countB = 0;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (game->board[i][j] == 'R') countR++;
            if (game->board[i][j] == 'B') countB++;
        }
    }
    return (countR == 0 || countB == 0);
}

int main() {
    GameState game;
    initializeBoard(&game);
    
    printf("Welcome to the Magical Checkers!\n");

    while (!isGameOver(&game)) {
        printBoard(&game);
        int x1, y1, x2, y2;

        printf("Player %s, make your move (x1 y1 x2 y2): ", game.playerOneTurn ? "Red (R)" : "Black (B)");
        scanf("%d %d %d %d", &x1, &y1, &x2, &y2);

        if (isValidMove(&game, x1, y1, x2, y2)) {
            makeMove(&game, x1, y1, x2, y2);
        } else {
            printf("Invalid move. Try again.\n");
        }
    }

    printBoard(&game);
    printf("Game Over! Player %s wins!\n", game.playerOneTurn ? "Black" : "Red");
    return 0;
}