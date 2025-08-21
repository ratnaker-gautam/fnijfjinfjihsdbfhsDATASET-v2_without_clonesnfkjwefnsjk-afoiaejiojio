//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: innovative
#include <stdio.h>
#include <stdlib.h>

#define SIZE 8

typedef enum { EMPTY, PLAYER1, PLAYER2 } Piece;
typedef struct {
    Piece board[SIZE][SIZE];
} GameState;

void initializeGame(GameState *game) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if ((i + j) % 2 == 1) {
                if (i < 3) {
                    game->board[i][j] = PLAYER1; // Player 1 Pieces
                } else if (i >= 5) {
                    game->board[i][j] = PLAYER2; // Player 2 Pieces
                } else {
                    game->board[i][j] = EMPTY; // Empty squares
                }
            } else {
                game->board[i][j] = EMPTY; // Empty squares
            }
        }
    }
}

void printBoard(const GameState *game) {
    printf("  a b c d e f g h\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", SIZE - i);
        for (int j = 0; j < SIZE; j++) {
            if (game->board[i][j] == PLAYER1) {
                printf("x ");
            } else if (game->board[i][j] == PLAYER2) {
                printf("o ");
            } else {
                printf("- ");
            }
        }
        printf("%d\n", SIZE - i);
    }
    printf("  a b c d e f g h\n");
}

int isValidMove(const GameState *game, int startX, int startY, int endX, int endY, Piece player) {
    if (endX < 0 || endX >= SIZE || endY < 0 || endY >= SIZE) return 0;
    if (game->board[endX][endY] != EMPTY) return 0;
    
    if (player == PLAYER1) {
        if (endX == startX + 1 && (endY == startY - 1 || endY == startY + 1)) return 1; // Move forward
        if (endX == startX + 2 && (endY == startY - 2 || endY == startY + 2) &&
            game->board[startX + 1][startY + (endY - startY) / 2] == PLAYER2) return 1; // Capture
    } else {
        if (endX == startX - 1 && (endY == startY - 1 || endY == startY + 1)) return 1; // Move backward
        if (endX == startX - 2 && (endY == startY - 2 || endY == startY + 2) &&
            game->board[startX - 1][startY + (endY - startY) / 2] == PLAYER1) return 1; // Capture
    }
    return 0;
}

void movePiece(GameState *game, int startX, int startY, int endX, int endY) {
    game->board[endX][endY] = game->board[startX][startY];
    game->board[startX][startY] = EMPTY;

    if (abs(endX - startX) == 2) { // Capturing
        game->board[(startX + endX) / 2][(startY + endY) / 2] = EMPTY; // Remove captured piece
    }
}

int isGameOver(const GameState *game) {
    int player1Pieces = 0, player2Pieces = 0;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (game->board[i][j] == PLAYER1) player1Pieces++;
            if (game->board[i][j] == PLAYER2) player2Pieces++;
        }
    }
    return player1Pieces == 0 || player2Pieces == 0; // Check for game over
}

void getCoordinates(const char *input, int *x, int *y) {
    *x = SIZE - (input[1] - '0');
    *y = input[0] - 'a';
}

int main() {
    GameState game;
    initializeGame(&game);

    Piece currentPlayer = PLAYER1;
    char move[5];

    while (!isGameOver(&game)) {
        printBoard(&game);
        printf("Player %d's turn. Enter your move (e.g., a3 b4): ", currentPlayer == PLAYER1 ? 1 : 2);
        fgets(move, sizeof(move), stdin);

        int startX, startY, endX, endY;
        getCoordinates(move, &startX, &startY);
        getCoordinates(move + 3, &endX, &endY);

        if (isValidMove(&game, startX, startY, endX, endY, currentPlayer)) {
            movePiece(&game, startX, startY, endX, endY);
            currentPlayer = (currentPlayer == PLAYER1) ? PLAYER2 : PLAYER1; // Switch player
        } else {
            printf("Invalid move! Try again.\n");
        }
    }

    printf("Game Over! Player %d wins!\n", currentPlayer == PLAYER1 ? 2 : 1);
    return 0;
}