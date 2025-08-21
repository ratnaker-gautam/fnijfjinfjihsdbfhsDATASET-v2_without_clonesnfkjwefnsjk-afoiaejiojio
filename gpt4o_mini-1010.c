//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: careful
#include <stdio.h>
#include <stdlib.h>

#define SIZE 8

typedef enum { EMPTY, PLAYER1, PLAYER2, KING1, KING2 } Piece;

typedef struct {
    Piece board[SIZE][SIZE];
    int currentPlayer;
} GameState;

void initializeBoard(GameState *game) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if ((i + j) % 2 == 1) {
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

void displayBoard(GameState *game) {
    printf("  a b c d e f g h\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", SIZE - i);
        for (int j = 0; j < SIZE; j++) {
            switch (game->board[i][j]) {
                case EMPTY: printf(". "); break;
                case PLAYER1: printf("x "); break;
                case PLAYER2: printf("o "); break;
                case KING1: printf("X "); break;
                case KING2: printf("O "); break;
            }
        }
        printf("\n");
    }
}

int isValidMove(int fromX, int fromY, int toX, int toY, GameState *game) {
    Piece piece = game->board[fromX][fromY];
    if (piece == EMPTY || (piece != game->currentPlayer && piece != KING1 && piece != KING2)) {
        return 0;
    }

    // Check if moving to an empty square
    if (game->board[toX][toY] != EMPTY) {
        return 0;
    }

    int direction = (piece == PLAYER1 || piece == KING1) ? 1 : -1;

    // Normal move
    if (toX == fromX + direction && abs(toY - fromY) == 1) {
        return 1;
    }

    // Capture move
    if (toX == fromX + 2 * direction && abs(toY - fromY) == 2) {
        int capturedX = fromX + direction;
        int capturedY = (toY + fromY) / 2;
        if ((game->board[capturedX][capturedY] == (piece == PLAYER1 ? PLAYER2 : PLAYER1)) ||
            (game->board[capturedX][capturedY] == (piece == KING1 ? KING2 : KING1))) {
            return 1;
        }
    }

    return 0;
}

void makeMove(int fromX, int fromY, int toX, int toY, GameState *game) {
    Piece piece = game->board[fromX][fromY];

    // Move the piece
    game->board[toX][toY] = piece;
    game->board[fromX][fromY] = EMPTY;

    // Check for capture
    if (abs(toX - fromX) == 2) {
        int capturedX = (fromX + toX) / 2;
        int capturedY = (fromY + toY) / 2;
        game->board[capturedX][capturedY] = EMPTY;
    }

    // Check for king promotion
    if (toX == 0 && piece == PLAYER1) {
        game->board[toX][toY] = KING1;
    } else if (toX == SIZE - 1 && piece == PLAYER2) {
        game->board[toX][toY] = KING2;
    }
}

void switchPlayer(GameState *game) {
    game->currentPlayer = (game->currentPlayer == PLAYER1) ? PLAYER2 : PLAYER1;
}

int main() {
    GameState game;
    initializeBoard(&game);

    while (1) {
        displayBoard(&game);
        printf("Player %d's turn. Enter your move (e.g., a3 b4): ", (game.currentPlayer == PLAYER1 ? 1 : 2));
        
        char fromCol, toCol;
        int fromRow, toRow;
        scanf(" %c%d %c%d", &fromCol, &fromRow, &toCol, &toRow);

        int fromX = SIZE - fromRow;
        int fromY = fromCol - 'a';
        int toX = SIZE - toRow;
        int toY = toCol - 'a';

        if (isValidMove(fromX, fromY, toX, toY, &game)) {
            makeMove(fromX, fromY, toX, toY, &game);
            switchPlayer(&game);
        } else {
            printf("Invalid move. Try again.\n");
        }
    }

    return 0;
}