//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: configurable
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8
#define EMPTY ' '
#define PLAYER1 'X'
#define PLAYER2 'O'

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
    int currentPlayer;
} Game;

void initializeBoard(Game *game) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 != 0 && i < 3) {
                game->board[i][j] = PLAYER1; // Player 1 pieces
            } else if ((i + j) % 2 != 0 && i > 4) {
                game->board[i][j] = PLAYER2; // Player 2 pieces
            } else {
                game->board[i][j] = EMPTY; // Empty squares
            }
        }
    }
}

void printBoard(Game *game) {
    printf("  A B C D E F G H\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", BOARD_SIZE - i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", game->board[i][j]);
        }
        printf("\n");
    }
}

int isValidMove(Game *game, int startX, int startY, int endX, int endY) {
    int direction = (game->currentPlayer == 1) ? -1 : 1; // Player 1 moves up, Player 2 moves down
    int opposingPlayer = (game->currentPlayer == 1) ? PLAYER2 : PLAYER1;

    // Check that the selected piece belongs to the current player
    if (game->board[startX][startY] != (game->currentPlayer == 1 ? PLAYER1 : PLAYER2)) {
        return 0;
    }

    // Check if the ending square is empty
    if (game->board[endX][endY] != EMPTY) {
        return 0;
    }

    // Check the move direction and distance
    if ((abs(endX - startX) == 1 && abs(endY - startY) == 1) || 
        (abs(endX - startX) == 2 && abs(endY - startY) == 2)) {
        
        if (abs(endX - startX) == 2) { // Jump move
            int middleX = (startX + endX) / 2;
            int middleY = (startY + endY) / 2;
            if (game->board[middleX][middleY] == opposingPlayer) {
                return 1; // Valid jump move
            } else {
                return 0; // No opposing piece to jump over
            }
        }

        return 1; // Valid single move
    }

    return 0; // Invalid move
}

void makeMove(Game *game, int startX, int startY, int endX, int endY) {
    // Move the piece
    game->board[endX][endY] = game->board[startX][startY];
    game->board[startX][startY] = EMPTY;

    // Handle jump move
    if (abs(endX - startX) == 2) {
        int middleX = (startX + endX) / 2;
        int middleY = (startY + endY) / 2;
        game->board[middleX][middleY] = EMPTY; // Remove jumped piece
    }
}

int isGameOver(Game *game) {
    int player1Pieces = 0, player2Pieces = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (game->board[i][j] == PLAYER1) player1Pieces++;
            if (game->board[i][j] == PLAYER2) player2Pieces++;
        }
    }
    return player1Pieces == 0 || player2Pieces == 0;
}

void switchPlayer(Game *game) {
    game->currentPlayer = (game->currentPlayer == 1) ? 2 : 1;
}

int main() {
    Game game;
    game.currentPlayer = 1;

    initializeBoard(&game);
    while (!isGameOver(&game)) {
        printBoard(&game);
        char startCol, endCol;
        int startRow, endRow;

        printf("Player %d's turn. Enter move (e.g., B6 A5): ", game.currentPlayer);
        scanf(" %c%d %c%d", &startCol, &startRow, &endCol, &endRow);

        int startX = BOARD_SIZE - startRow;
        int startY = startCol - 'A';
        int endX = BOARD_SIZE - endRow;
        int endY = endCol - 'A';

        if (isValidMove(&game, startX, startY, endX, endY)) {
            makeMove(&game, startX, startY, endX, endY);
            switchPlayer(&game);
        } else {
            printf("Invalid move. Try again.\n");
        }
    }

    printf("Game Over!\n");
    printBoard(&game);
    
    return 0;
}