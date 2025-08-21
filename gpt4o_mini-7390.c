//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>

#define SIZE 8

typedef struct {
    char board[SIZE][SIZE];
    char currentPlayer;
} CheckersGame;

// Function prototypes
void initializeBoard(CheckersGame *game);
void printBoard(const CheckersGame *game);
int isValidMove(CheckersGame *game, int startX, int startY, int endX, int endY);
int isCapture(CheckersGame *game, int startX, int startY, int endX, int endY);
void movePiece(CheckersGame *game, int startX, int startY, int endX, int endY);
void switchPlayer(CheckersGame *game);
int isGameOver(CheckersGame *game);

int main() {
    CheckersGame game;
    initializeBoard(&game);
    printBoard(&game);

    while (!isGameOver(&game)) {
        int startX, startY, endX, endY;
        printf("Player %c, enter your move (startX startY endX endY): ", game.currentPlayer);
        scanf("%d %d %d %d", &startX, &startY, &endX, &endY);

        if (isValidMove(&game, startX, startY, endX, endY)) {
            movePiece(&game, startX, startY, endX, endY);
            printBoard(&game);
            switchPlayer(&game);
        } else {
            printf("Invalid move, try again.\n");
        }
    }

    printf("Game over! Player %c wins!\n", game.currentPlayer == 'X' ? 'O' : 'X');
    return 0;
}

void initializeBoard(CheckersGame *game) {
    memset(game->board, ' ', SIZE * SIZE);
    for (int i = 0; i < SIZE; i++) {
        for (int j = (i % 2 == 0 ? 1 : 0); j < SIZE; j += 2) {
            if (i < 3) {
                game->board[i][j] = 'O'; // Player O's pieces
            } else if (i > 4) {
                game->board[i][j] = 'X'; // Player X's pieces
            }
        }
    }
    game->currentPlayer = 'X'; // Player X starts
}

void printBoard(const CheckersGame *game) {
    printf("  a b c d e f g h\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", SIZE - i);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", game->board[i][j]);
        }
        printf("\n");
    }
}

int isValidMove(CheckersGame *game, int startX, int startY, int endX, int endY) {
    if (startX < 0 || startX >= SIZE || startY < 0 || startY >= SIZE ||
        endX < 0 || endX >= SIZE || endY < 0 || endY >= SIZE) {
        return 0;  // Out of bounds
    }
    char piece = game->board[startX][startY];
    if (piece != game->currentPlayer) {
        return 0;  // Not the player's piece
    }
    if (game->board[endX][endY] != ' ') {
        return 0;  // Destination not empty
    }
    return !isCapture(game, startX, startY, endX, endY) || ((startX + endX) % 2 == 1 && abs(startX - endX) == 1);
}

int isCapture(CheckersGame *game, int startX, int startY, int endX, int endY) {
    int midX = (startX + endX) / 2;
    int midY = (startY + endY) / 2;
    char midPiece = game->board[midX][midY];
    return (abs(startX - endX) == 2 && abs(startY - endY) == 2 && midPiece != ' ' && midPiece != game->currentPlayer);
}

void movePiece(CheckersGame *game, int startX, int startY, int endX, int endY) {
    game->board[endX][endY] = game->board[startX][startY]; // Move the piece
    game->board[startX][startY] = ' '; // Empty the original position

    // Check for capture
    if (isCapture(game, startX, startY, endX, endY)) {
        int midX = (startX + endX) / 2;
        int midY = (startY + endY) / 2;
        game->board[midX][midY] = ' '; // Remove the captured piece
    }
}

void switchPlayer(CheckersGame *game) {
    game->currentPlayer = (game->currentPlayer == 'X') ? 'O' : 'X'; // Switch turn
}

int isGameOver(CheckersGame *game) {
    int p1Count = 0, p2Count = 0; // Count pieces for each player
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (game->board[i][j] == 'X') p1Count++;
            if (game->board[i][j] == 'O') p2Count++;
        }
    }
    return (p1Count == 0 || p2Count == 0); // Game is over if one player has no pieces left
}