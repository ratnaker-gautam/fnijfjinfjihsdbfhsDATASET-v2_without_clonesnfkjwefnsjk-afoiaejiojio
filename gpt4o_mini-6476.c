//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: random
#include <stdio.h>
#include <stdlib.h>

#define SIZE 8

typedef struct {
    char board[SIZE][SIZE];
    char player1;
    char player2;
} Game;

void initializeBoard(Game *game) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if ((i + j) % 2 != 0) {  // Check for odd positions
                if (i < 3) {
                    game->board[i][j] = 'B';  // Player 1 pieces
                } else if (i > 4) {
                    game->board[i][j] = 'R';  // Player 2 pieces
                } else {
                    game->board[i][j] = ' ';
                }
            } else {
                game->board[i][j] = ' ';  // Empty positions
            }
        }
    }
}

void printBoard(Game *game) {
    printf("  A B C D E F G H\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", i + 1);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", game->board[i][j]);
        }
        printf("\n");
    }
}

int isValidMove(Game *game, int startX, int startY, int endX, int endY) {
    // Move must be on the board
    if (endX < 0 || endX >= SIZE || endY < 0 || endY >= SIZE) {
        return 0;
    }
    
    // Move must be to an empty space
    if (game->board[endX][endY] != ' ') {
        return 0;
    }

    // Calculate distance moved
    int dx = endX - startX;
    int dy = endY - startY;

    // Valid moves: diagonal and by one square
    if ((abs(dx) == 1 && abs(dy) == 1) || (abs(dx) == 2 && abs(dy) == 2)) {
        // If the move is a double jump, there must be an opponent piece in between
        if (abs(dx) == 2) {
            int midX = (startX + endX) / 2;
            int midY = (startY + endY) / 2;
            if (game->board[midX][midY] == ' ' || 
                (game->board[midX][midY] == game->player1 || game->board[midX][midY] == game->player2)) {
                return 0;
            }
        }
        return 1;  // Valid move
    }
    return 0;  // Invalid move
}

void makeMove(Game *game, int startX, int startY, int endX, int endY) {
    char piece = game->board[startX][startY];
    game->board[endX][endY] = piece;
    game->board[startX][startY] = ' ';  // Empty the starting position

    // Check for capture
    if (abs(endX - startX) == 2 && abs(endY - startY) == 2) {
        int midX = (startX + endX) / 2;
        int midY = (startY + endY) / 2;
        game->board[midX][midY] = ' ';  // Remove the captured piece
    }
}

int main() {
    Game game;
    game.player1 = 'B';
    game.player2 = 'R';
    initializeBoard(&game);
    printBoard(&game);

    int startX, startY, endX, endY;
    char startCol, endCol;
    char turn = game.player1;
    int game_over = 0;

    while (!game_over) {
        printf("Player %c's turn. Enter move (e.g., B2 C3): ", turn);
        scanf(" %c%d %c%d", &startCol, &startX, &endCol, &endX);
        startY = startCol - 'A';  // Convert char column to int index
        endY = endCol - 'A';       // Convert char column to int index
        startX -= 1;               // Adjust for 0-indexed array
        endX -= 1;

        if (isValidMove(&game, startX, startY, endX, endY)) {
            makeMove(&game, startX, startY, endX, endY);
            printBoard(&game);
            turn = (turn == game.player1) ? game.player2 : game.player1;  // Switch turn
        } else {
            printf("Invalid move! Try again.\n");
        }
    }

    return 0;
}