//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8
#define EMPTY ' '
#define PLAYER1 'X'
#define PLAYER2 'O'

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
    int turn;
} Game;

void initializeBoard(Game *game) {
    memset(game->board, EMPTY, sizeof(game->board));
    for (int i = 0; i < 3; i++) {
        for (int j = (i % 2); j < BOARD_SIZE; j += 2) {
            game->board[i][j] = PLAYER2;
        }
    }
    for (int i = 5; i < BOARD_SIZE; i++) {
        for (int j = (i % 2); j < BOARD_SIZE; j += 2) {
            game->board[i][j] = PLAYER1;
        }
    }
    game->turn = 1;
}

void printBoard(Game *game) {
    printf("  0 1 2 3 4 5 6 7\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", game->board[i][j]);
        }
        printf("\n");
    }
}

int isValidMove(Game *game, int startX, int startY, int endX, int endY) {
    if (endX < 0 || endX >= BOARD_SIZE || endY < 0 || endY >= BOARD_SIZE) {
        return 0;
    }
    if (game->board[endX][endY] != EMPTY) {
        return 0;
    }
    if (game->turn % 2 == 1 && game->board[startX][startY] == PLAYER1) {
        if (endX == startX - 1 && (endY == startY - 1 || endY == startY + 1)) {
            return 1;
        }
        if (endX == startX - 2 && (endY == startY - 2 || endY == startY + 2) &&
            (game->board[startX - 1][(startY + endY) / 2] == PLAYER2)) {
            return 1;
        }
    }
    if (game->turn % 2 == 0 && game->board[startX][startY] == PLAYER2) {
        if (endX == startX + 1 && (endY == startY - 1 || endY == startY + 1)) {
            return 1;
        }
        if (endX == startX + 2 && (endY == startY - 2 || endY == startY + 2) &&
            (game->board[startX + 1][(startY + endY) / 2] == PLAYER1)) {
            return 1;
        }
    }
    return 0;
}

void makeMove(Game *game, int startX, int startY, int endX, int endY) {
    game->board[endX][endY] = game->board[startX][startY];
    game->board[startX][startY] = EMPTY;

    if (abs(startX - endX) == 2) {
        int removedX = (startX + endX) / 2;
        int removedY = (startY + endY) / 2;
        game->board[removedX][removedY] = EMPTY;
    }
}

int isGameOver(Game *game) {
    int count1 = 0, count2 = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (game->board[i][j] == PLAYER1) count1++;
            if (game->board[i][j] == PLAYER2) count2++;
        }
    }
    return count1 == 0 || count2 == 0;
}

void switchTurn(Game *game) {
    game->turn++;
}

int main() {
    Game game;
    initializeBoard(&game);

    while (!isGameOver(&game)) {
        printBoard(&game);
        printf("Player %d's turn (%c). Enter move (startX startY endX endY): ", (game.turn % 2) + 1, (game.turn % 2) == 0 ? PLAYER2 : PLAYER1);
        
        int startX, startY, endX, endY;
        scanf("%d %d %d %d", &startX, &startY, &endX, &endY);
        
        if (isValidMove(&game, startX, startY, endX, endY)) {
            makeMove(&game, startX, startY, endX, endY);
            switchTurn(&game);
        } else {
            printf("Invalid move! Please try again.\n");
        }
    }

    printf("Game over! Player %d wins!\n", (game.turn % 2) + 1);
    return 0;
}