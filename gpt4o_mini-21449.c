//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>

#define SIZE 8

typedef enum { EMPTY, PLAYER1, PLAYER2, KING1, KING2 } Piece;

typedef struct {
    Piece board[SIZE][SIZE];
    int playerTurn;
} GameState;

void initializeBoard(GameState *game) {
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
    game->playerTurn = 1;  // Player 1 starts
}

void printBoard(const GameState *game) {
    printf("   A B C D E F G H\n");
    printf("  -----------------\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d| ", i + 1);
        for (int j = 0; j < SIZE; j++) {
            switch (game->board[i][j]) {
                case EMPTY: printf(". "); break;
                case PLAYER1: printf("P "); break;
                case PLAYER2: printf("p "); break;
                case KING1: printf("K "); break;
                case KING2: printf("k "); break;
            }
        }
        printf("\n");
    }
}

int isValidMove(GameState *game, int startX, int startY, int endX, int endY) {
    if (endX < 0 || endX >= SIZE || endY < 0 || endY >= SIZE) return 0;
    if (game->board[endX][endY] != EMPTY) return 0;
    int direction = (game->playerTurn == 1) ? 1 : -1;
    if (endX - startX == direction && abs(endY - startY) == 1) {
        return 1; // normal move
    } else if (endX - startX == 2 * direction && abs(endY - startY) == 2) {
        int midX = (startX + endX) / 2;
        int midY = (startY + endY) / 2;
        if (game->board[midX][midY] == (game->playerTurn == 1 ? PLAYER2 : PLAYER1) || 
            game->board[midX][midY] == (game->playerTurn == 1 ? KING2 : KING1)) {
            return 2; // capture move
        }
    }
    return 0;
}

void movePiece(GameState *game, int startX, int startY, int endX, int endY) {
    if (isValidMove(game, startX, startY, endX, endY) == 2) {
        int midX = (startX + endX) / 2;
        int midY = (startY + endY) / 2;
        game->board[midX][midY] = EMPTY; // remove captured piece
    }
    game->board[endX][endY] = (game->playerTurn == 1 && endX == SIZE - 1) ? KING1 : 
                               (game->playerTurn == 2 && endX == 0) ? KING2 : 
                                (game->playerTurn == 1) ? PLAYER1 : PLAYER2;
    game->board[startX][startY] = EMPTY;
}

void playGame() {
    GameState game;
    initializeBoard(&game);
    int startX, startY, endX, endY;

    while (1) {
        printBoard(&game);
        printf("Player %d's turn\n", game.playerTurn);
        char startCol, endCol;
        printf("Enter move (e.g. A1 B2): ");
        scanf(" %c%d %c%d", &startCol, &startX, &endCol, &endX);
        startY = startCol - 'A';
        endY = endCol - 'A';
        startX--;
        endX--;

        if (isValidMove(&game, startX, startY, endX, endY)) {
            movePiece(&game, startX, startY, endX, endY);
            game.playerTurn = (game.playerTurn == 1) ? 2 : 1; // switch turns
        } else {
            printf("Invalid move. Try again.\n");
        }
    }
}

int main() {
    playGame();
    return 0;
}