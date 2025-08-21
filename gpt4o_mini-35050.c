//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: scalable
#include <stdio.h>
#include <stdlib.h>

#define SIZE 8

typedef enum { EMPTY, PLAYER1, PLAYER2 } Piece;

typedef struct {
    Piece board[SIZE][SIZE];
} Game;

void initializeGame(Game *game);
void printBoard(const Game *game);
int isValidMove(const Game *game, int srcX, int srcY, int destX, int destY, Piece player);
void movePiece(Game *game, int srcX, int srcY, int destX, int destY);
int hasPlayerWon(const Game *game, Piece player);
void switchPlayer(Piece *currentPlayer);

int main() {
    Game game;
    initializeGame(&game);

    Piece currentPlayer = PLAYER1;
    int srcX, srcY, destX, destY;

    while (1) {
        printBoard(&game);
        printf("Player %d's turn. Enter your move (srcX srcY destX destY): ", currentPlayer);
        scanf("%d %d %d %d", &srcX, &srcY, &destX, &destY);

        if (isValidMove(&game, srcX, srcY, destX, destY, currentPlayer)) {
            movePiece(&game, srcX, srcY, destX, destY);
            if (hasPlayerWon(&game, currentPlayer)) {
                printBoard(&game);
                printf("Player %d has won!\n", currentPlayer);
                break;
            }
            switchPlayer(&currentPlayer);
        } else {
            printf("Invalid move. Try again.\n");
        }
    }

    return 0;
}

void initializeGame(Game *game) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            game->board[i][j] = EMPTY;
        }
    }

    for (int i = 0; i < 3; i++) {
        for (int j = (i % 2); j < SIZE; j += 2) {
            game->board[i][j] = PLAYER1;
        }
    }

    for (int i = 5; i < 8; i++) {
        for (int j = (i % 2); j < SIZE; j += 2) {
            game->board[i][j] = PLAYER2;
        }
    }
}

void printBoard(const Game *game) {
    printf("\n  0 1 2 3 4 5 6 7\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", i);
        for (int j = 0; j < SIZE; j++) {
            switch (game->board[i][j]) {
                case EMPTY:
                    printf(". ");
                    break;
                case PLAYER1:
                    printf("X ");
                    break;
                case PLAYER2:
                    printf("O ");
                    break;
            }
        }
        printf("\n");
    }
}

int isValidMove(const Game *game, int srcX, int srcY, int destX, int destY, Piece player) {
    if (srcX < 0 || srcX >= SIZE || srcY < 0 || srcY >= SIZE ||
        destX < 0 || destX >= SIZE || destY < 0 || destY >= SIZE) {
        return 0;
    }

    if (game->board[srcX][srcY] != player || game->board[destX][destY] != EMPTY) {
        return 0;
    }

    int dx = abs(destX - srcX);
    int dy = abs(destY - srcY);
    
    if (dx == 1 && dy == 1) {
        return 1; // regular move
    }
    if (dx == 2 && dy == 2) {
        int midX = (srcX + destX) / 2;
        int midY = (srcY + destY) / 2;
        if (game->board[midX][midY] != player && game->board[midX][midY] != EMPTY) {
            return 1; // jump move
        }
    }
    return 0;
}

void movePiece(Game *game, int srcX, int srcY, int destX, int destY) {
    game->board[destX][destY] = game->board[srcX][srcY];
    game->board[srcX][srcY] = EMPTY;

    if (abs(destX - srcX) == 2) {
        int midX = (srcX + destX) / 2;
        int midY = (srcY + destY) / 2;
        game->board[midX][midY] = EMPTY; // capture opponent
    }
}

int hasPlayerWon(const Game *game, Piece player) {
    Piece opponent = (player == PLAYER1) ? PLAYER2 : PLAYER1;
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (game->board[i][j] == opponent) {
                return 0;
            }
        }
    }
    return 1;
}

void switchPlayer(Piece *currentPlayer) {
    *currentPlayer = (*currentPlayer == PLAYER1) ? PLAYER2 : PLAYER1;
}