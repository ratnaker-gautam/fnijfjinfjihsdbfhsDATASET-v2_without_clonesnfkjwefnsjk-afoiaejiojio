//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: sophisticated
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

void initializeBoard(Game *game);
void printBoard(Game *game);
int isValidMove(Game *game, int startX, int startY, int endX, int endY);
void makeMove(Game *game, int startX, int startY, int endX, int endY);
void switchPlayer(Game *game);
int isGameOver(Game *game);
void playGame();

int main() {
    playGame();
    return 0;
}

void initializeBoard(Game *game) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 1 && i < 3) {
                game->board[i][j] = PLAYER1;
            } else if ((i + j) % 2 == 1 && i > 4) {
                game->board[i][j] = PLAYER2;
            } else {
                game->board[i][j] = EMPTY;
            }
        }
    }
    game->currentPlayer = 1;
}

void printBoard(Game *game) {
    printf("  A B C D E F G H\n");
    printf(" -----------------\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d|", i + 1);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c|", game->board[i][j]);
        }
        printf("\n -----------------\n");
    }
}

int isValidMove(Game *game, int startX, int startY, int endX, int endY) {
    char playerPiece = game->currentPlayer == 1 ? PLAYER1 : PLAYER2;
    int direction = game->currentPlayer == 1 ? 1 : -1;

    if (endY < 0 || endY >= BOARD_SIZE || endX < 0 || endX >= BOARD_SIZE) {
        return 0;  // Move is out of bounds
    }

    if (game->board[endX][endY] != EMPTY) {
        return 0; // Destination is not empty
    }

    if ((endX - startX == direction) && (abs(endY - startY) == 1)) {
        return 1; // Normal move
    }
    if ((endX - startX == 2 * direction) && (abs(endY - startY) == 2)) {
        int jumpedX = (startX + endX) / 2;
        int jumpedY = (startY + endY) / 2;
        char opponentPiece = game->currentPlayer == 1 ? PLAYER2 : PLAYER1;

        if (game->board[jumpedX][jumpedY] == opponentPiece) {
            return 1; // Jump move
        }
    }
    return 0; // Invalid move
}

void makeMove(Game *game, int startX, int startY, int endX, int endY) {
    game->board[endX][endY] = game->board[startX][startY];
    game->board[startX][startY] = EMPTY;

    // Remove jumped piece if it's a jump move
    if (abs(endX - startX) == 2) {
        int jumpedX = (startX + endX) / 2;
        int jumpedY = (startY + endY) / 2;
        game->board[jumpedX][jumpedY] = EMPTY;
    }
}

void switchPlayer(Game *game) {
    game->currentPlayer = (game->currentPlayer == 1) ? 2 : 1;
}

int isGameOver(Game *game) {
    int player1Pieces = 0;
    int player2Pieces = 0;

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (game->board[i][j] == PLAYER1) {
                player1Pieces++;
            } else if (game->board[i][j] == PLAYER2) {
                player2Pieces++;
            }
        }
    }

    return player1Pieces == 0 || player2Pieces == 0;
}

void playGame() {
    Game game;
    initializeBoard(&game);
    int startX, startY, endX, endY;
    char columns[] = "ABCDEFGH";

    while (!isGameOver(&game)) {
        printBoard(&game);
        printf("Player %d, enter your move (e.g., A3 B4): ", game.currentPlayer);

        char startCol, endCol;
        scanf(" %c%d %c%d", &startCol, &startX, &endCol, &endX);

        startY = startCol - 'A';
        endY = endCol - 'A';
        startX -= 1;  // Adjust for 0-indexing
        endX -= 1;    // Adjust for 0-indexing

        if (isValidMove(&game, startX, startY, endX, endY)) {
            makeMove(&game, startX, startY, endX, endY);
            switchPlayer(&game);
        } else {
            printf("Invalid move! Try again.\n");
        }
    }
    printf("Game over! Player %d wins!\n", (game.currentPlayer == 1) ? 2 : 1);
}