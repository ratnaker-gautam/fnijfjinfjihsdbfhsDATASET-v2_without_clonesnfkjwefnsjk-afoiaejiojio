//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 8
#define EMPTY ' '
#define PLAYER1 'X'
#define PLAYER2 'O'

typedef struct {
    char board[SIZE][SIZE];
    char currentPlayer;
} Game;

void initializeBoard(Game *game) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if ((i + j) % 2 != 0) {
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
    game->currentPlayer = PLAYER1;
}

void printBoard(Game *game) {
    printf("   A B C D E F G H\n");
    printf("  +----------------+\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d |", i + 1);
        for (int j = 0; j < SIZE; j++) {
            printf(" %c", game->board[i][j]);
        }
        printf(" |\n");
    }
    printf("  +----------------+\n");
}

int isValidMove(Game *game, int fromRow, int fromCol, int toRow, int toCol) {
    int direction = (game->currentPlayer == PLAYER1) ? 1 : -1;
    if (toRow < 0 || toRow >= SIZE || toCol < 0 || toCol >= SIZE || 
        (game->board[toRow][toCol] != EMPTY)) {
        return 0;
    }
    if (fromRow + direction == toRow && (fromCol - 1 == toCol || fromCol + 1 == toCol)) {
        return 1; // Simple move
    }
    // Check for jump move
    if (fromRow + 2 * direction == toRow && 
        ((fromCol - 2 == toCol && game->board[fromRow + direction][fromCol - 1] != EMPTY && game->board[fromRow + direction][fromCol - 1] != game->currentPlayer) ||
         (fromCol + 2 == toCol && game->board[fromRow + direction][fromCol + 1] != EMPTY && game->board[fromRow + direction][fromCol + 1] != game->currentPlayer))) {
        return 1; // Jump move
    }
    return 0;
}

void makeMove(Game *game, int fromRow, int fromCol, int toRow, int toCol) {
    game->board[toRow][toCol] = game->board[fromRow][fromCol];
    game->board[fromRow][fromCol] = EMPTY;

    int direction = (game->currentPlayer == PLAYER1) ? 1 : -1;
    // Check for jumps
    if (abs(fromRow - toRow) == 2) {
        int capturedRow = (fromRow + toRow) / 2;
        int capturedCol = (fromCol + toCol) / 2;
        game->board[capturedRow][capturedCol] = EMPTY; // Remove the captured piece
    }
}

void switchPlayer(Game *game) {
    game->currentPlayer = (game->currentPlayer == PLAYER1) ? PLAYER2 : PLAYER1;
}

int hasPossibleMoves(Game *game, char player) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (game->board[i][j] == player) {
                // Check possible moves for the player's pieces
                for (int dRow = -1; dRow <= 1; dRow += 2) {
                    for (int dCol = -1; dCol <= 1; dCol += 2) {
                        if (isValidMove(game, i, j, i + dRow, j + dCol) ||
                            isValidMove(game, i, j, i + 2 * dRow, j + 2 * dCol)) {
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}

void playGame() {
    Game game;
    initializeBoard(&game);
    int fromRow, fromCol, toRow, toCol;
    char input[5];

    while (1) {
        printBoard(&game);
        if (!hasPossibleMoves(&game, game.currentPlayer)) {
            printf("Player %c has no possible moves. Game over!\n", game.currentPlayer);
            break;
        }
        printf("Player %c, enter your move (e.g., A3 B4): ", game.currentPlayer);
        fgets(input, sizeof(input), stdin);
        fromRow = input[1] - '1'; // Row index (0-7)
        fromCol = input[0] - 'A'; // Column index (0-7)
        toRow = input[4] - '1'; 
        toCol = input[3] - 'A'; 
        
        if (isValidMove(&game, fromRow, fromCol, toRow, toCol)) {
            makeMove(&game, fromRow, fromCol, toRow, toCol);
            switchPlayer(&game);
        } else {
            printf("Invalid move. Try again.\n");
        }
    }
}

int main() {
    playGame();
    return 0;
}