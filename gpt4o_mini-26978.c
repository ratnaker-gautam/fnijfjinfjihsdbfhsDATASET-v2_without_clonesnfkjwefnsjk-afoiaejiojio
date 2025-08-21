//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: optimized
#include <stdio.h>
#include <stdlib.h>

#define SIZE 8

typedef struct {
    char board[SIZE][SIZE];
    char currentPlayer;
} Game;

void initializeBoard(Game *game) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (i % 2 == 0 && j % 2 == 1 && i < 3) {
                game->board[i][j] = 'B';  // Black pieces
            } else if (i % 2 == 1 && j % 2 == 0 && i < 3) {
                game->board[i][j] = 'B';
            } else if (i % 2 == 0 && j % 2 == 1 && i > 4) {
                game->board[i][j] = 'R';  // Red pieces
            } else if (i % 2 == 1 && j % 2 == 0 && i > 4) {
                game->board[i][j] = 'R';
            } else {
                game->board[i][j] = '.';   // Empty
            }
        }
    }
    game->currentPlayer = 'R'; // Red starts first.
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

int isValidMove(Game *game, int sRow, int sCol, int dRow, int dCol) {
    if (dRow < 0 || dRow >= SIZE || dCol < 0 || dCol >= SIZE || 
        game->board[dRow][dCol] != '.' || game->board[sRow][sCol] == '.') {
        return 0; // Invalid move
    }
    
    int direction = (game->currentPlayer == 'R') ? -1 : 1;  
    if (dRow == sRow + direction && (dCol == sCol - 1 || dCol == sCol + 1)) {
        return 1; // Regular move
    }
    
    // Check for captures
    if (dRow == sRow + 2 * direction && (dCol == sCol - 2 || dCol == sCol + 2)) {
        int midRow = sRow + direction;
        int midCol = sCol + (dCol - sCol) / 2;
        if ((game->board[midRow][midCol] == 'B' && game->currentPlayer == 'R') || 
            (game->board[midRow][midCol] == 'R' && game->currentPlayer == 'B')) {
            return 1; // Capture move
        }
    }
    
    return 0; // Invalid move
}

void makeMove(Game *game, int sRow, int sCol, int dRow, int dCol) {
    game->board[dRow][dCol] = game->board[sRow][sCol]; // Move piece
    game->board[sRow][sCol] = '.'; // Empty old position
    
    // Capture logic
    int direction = (game->currentPlayer == 'R') ? -1 : 1;
    if (abs(dRow - sRow) == 2) {
        int midRow = sRow + direction;
        int midCol = sCol + (dCol - sCol) / 2;
        game->board[midRow][midCol] = '.'; // Remove captured piece
    }

    // Change player's turn
    game->currentPlayer = (game->currentPlayer == 'R') ? 'B' : 'R';
}

int main() {
    Game game;
    initializeBoard(&game);

    while (1) {
        printBoard(&game);
        int sRow, sCol, dRow, dCol;

        printf("Player %c, enter move (source row source col destination row destination col): ", game.currentPlayer);
        scanf("%d %d %d %d", &sRow, &sCol, &dRow, &dCol);

        if (isValidMove(&game, sRow, sCol, dRow, dCol)) {
            makeMove(&game, sRow, sCol, dRow, dCol);
        } else {
            printf("Invalid move. Try again.\n");
        }
    }

    return 0;
}