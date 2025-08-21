//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: modular
#include <stdio.h>
#include <stdlib.h>

#define SIZE 8

typedef enum { EMPTY, RED, BLACK } Piece;
typedef struct {
    Piece board[SIZE][SIZE];
    int currentPlayer;
} Game;

// Function Prototypes
void initializeGame(Game *game);
void displayBoard(Game game);
int isMoveValid(Game game, int startX, int startY, int endX, int endY);
void makeMove(Game *game, int startX, int startY, int endX, int endY);
int hasValidMoves(Game game);
void switchPlayer(Game *game);

int main() {
    Game game;
    initializeGame(&game);
    int startX, startY, endX, endY;

    while (hasValidMoves(game)) {
        displayBoard(game);
        printf("Player %d's turn. Enter move (startX startY endX endY): ", game.currentPlayer);
        scanf("%d %d %d %d", &startX, &startY, &endX, &endY);

        if (isMoveValid(game, startX, startY, endX, endY)) {
            makeMove(&game, startX, startY, endX, endY);
            switchPlayer(&game);
        } else {
            printf("Invalid move! Try again.\n");
        }
    }

    printf("Game Over! Player %d has no valid moves.\n", game.currentPlayer);
    return 0;
}

void initializeGame(Game *game) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (i < 3 && (i + j) % 2 == 1) {
                game->board[i][j] = RED;
            } else if (i > 4 && (i + j) % 2 == 1) {
                game->board[i][j] = BLACK;
            } else {
                game->board[i][j] = EMPTY;
            }
        }
    }
    game->currentPlayer = RED;
}

void displayBoard(Game game) {
    printf("\n  A B C D E F G H\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", i + 1);
        for (int j = 0; j < SIZE; j++) {
            switch (game.board[i][j]) {
                case RED:
                    printf("R ");
                    break;
                case BLACK:
                    printf("B ");
                    break;
                case EMPTY:
                    printf(". ");
                    break;
            }
        }
        printf("\n");
    }
}

int isMoveValid(Game game, int startX, int startY, int endX, int endY) {
    if (startX < 1 || startX > SIZE || startY < 1 || startY > SIZE ||
        endX < 1 || endX > SIZE || endY < 1 || endY > SIZE) {
        return 0; // Out of bounds
    }
    startX--; startY--; endX--; endY--; // Convert to 0-indexed

    if (game.board[startX][startY] != game.currentPlayer ||
        game.board[endX][endY] != EMPTY) {
        return 0; // Not own piece or destination is not empty
    }

    int direction = (game.currentPlayer == RED) ? 1 : -1;
    int diffX = endX - startX;
    int diffY = endY - startY;

    if (diffX == direction && abs(diffY) == 1) {
        return 1; // Normal move
    } else if (diffX == direction * 2 && abs(diffY) == 2) {
        int midX = (startX + endX) / 2;
        int midY = (startY + endY) / 2;
        if (game.board[midX][midY] != EMPTY && game.board[midX][midY] != game.currentPlayer) {
            return 1; // Capture move
        }
    }

    return 0; // Invalid move
}

void makeMove(Game *game, int startX, int startY, int endX, int endY) {
    startX--; startY--; endX--; endY--; // Convert to 0-indexed
    game->board[endX][endY] = game->board[startX][startY]; // Move piece
    game->board[startX][startY] = EMPTY; // Empty original position

    // Capture move
    if (abs(endX - startX) == 2) {
        int midX = (startX + endX) / 2;
        int midY = (startY + endY) / 2;
        game->board[midX][midY] = EMPTY; // Remove captured piece
    }
}

int hasValidMoves(Game game) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (game.board[i][j] == game.currentPlayer) {
                if (isMoveValid(game, i + 1, j + 1, i + 2, j + 2) || 
                    isMoveValid(game, i + 1, j + 1, i + 2, j) || 
                    isMoveValid(game, i + 1, j + 1, i + 2, j - 2)) {
                    return 1; // Has valid move
                }
            }
        }
    }
    return 0; // No valid moves
}

void switchPlayer(Game *game) {
    game->currentPlayer = (game->currentPlayer == RED) ? BLACK : RED;
}