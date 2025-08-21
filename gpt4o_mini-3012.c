//GPT-4o-mini DATASET v1.0 Category: Checkers Game ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define BOARD_SIZE 8
#define EMPTY ' '
#define RED 'R'
#define BLACK 'B'

typedef struct {
    char board[BOARD_SIZE][BOARD_SIZE];
    char player;
} Game;

void initializeBoard(Game *game) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 1) {
                if (i < 3) game->board[i][j] = BLACK;
                else if (i > 4) game->board[i][j] = RED;
                else game->board[i][j] = EMPTY;
            } else {
                game->board[i][j] = EMPTY;
            }
        }
    }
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

bool isValidMove(Game *game, int startRow, int startCol, int endRow, int endCol) {
    if (endRow < 0 || endRow >= BOARD_SIZE || endCol < 0 || endCol >= BOARD_SIZE) return false;
    if (game->board[endRow][endCol] != EMPTY) return false;
    if (game->player == RED) {
        return (startRow - endRow == 1) && (abs(startCol - endCol) == 1);
    } else {
        return (endRow - startRow == 1) && (abs(startCol - endCol) == 1);
    }
}

void makeMove(Game *game, int startRow, int startCol, int endRow, int endCol) {
    game->board[endRow][endCol] = game->board[startRow][startCol];
    game->board[startRow][startCol] = EMPTY;
}

bool isGameOver(Game *game) {
    int redCount = 0, blackCount = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (game->board[i][j] == RED) redCount++;
            else if (game->board[i][j] == BLACK) blackCount++;
        }
    }
    return redCount == 0 || blackCount == 0;
}

void switchPlayer(Game *game) {
    game->player = (game->player == RED) ? BLACK : RED;
}

int main() {
    Game game;
    game.player = RED;
    initializeBoard(&game);

    while (!isGameOver(&game)) {
        printBoard(&game);
        int startRow, startCol, endRow, endCol;
        printf("Player %c, enter your move (startRow startCol endRow endCol): ", game.player);
        scanf("%d %d %d %d", &startRow, &startCol, &endRow, &endCol);

        if (isValidMove(&game, startRow, startCol, endRow, endCol)) {
            makeMove(&game, startRow, startCol, endRow, endCol);
            switchPlayer(&game);
        } else {
            printf("Invalid move. Please try again.\n");
        }
    }
    printf("Game Over! Player %c wins!\n", (game.player == RED) ? BLACK : RED);
    return 0;
}