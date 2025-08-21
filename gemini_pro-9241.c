//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8
#define RED 1
#define BLACK 2
#define EMPTY 0

typedef struct {
    int row;
    int col;
} Position;

typedef struct {
    int player;
    int king;
} Piece;

typedef struct {
    Piece board[BOARD_SIZE][BOARD_SIZE];
    int currentPlayer;
    int gameOver;
} Game;

void initializeGame(Game *game) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (i < 3) {
                game->board[i][j].player = RED;
            } else if (i > 4) {
                game->board[i][j].player = BLACK;
            } else {
                game->board[i][j].player = EMPTY;
            }
            game->board[i][j].king = 0;
        }
    }
    game->currentPlayer = RED;
    game->gameOver = 0;
}

void printBoard(Game *game) {
    printf("  ");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i);
    }
    printf("\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (game->board[i][j].player == RED) {
                printf("R ");
            } else if (game->board[i][j].player == BLACK) {
                printf("B ");
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }
}

int validMove(Game *game, Position start, Position end) {
    if (start.row < 0 || start.row >= BOARD_SIZE || start.col < 0 || start.col >= BOARD_SIZE) {
        return 0;
    }
    if (end.row < 0 || end.row >= BOARD_SIZE || end.col < 0 || end.col >= BOARD_SIZE) {
        return 0;
    }
    if (game->board[start.row][start.col].player != game->currentPlayer) {
        return 0;
    }
    if (game->board[end.row][end.col].player != EMPTY) {
        return 0;
    }
    if (abs(start.row - end.row) != 1 || abs(start.col - end.col) != 1) {
        return 0;
    }
    return 1;
}

int jumpMove(Game *game, Position start, Position end) {
    if (!validMove(game, start, end)) {
        return 0;
    }
    int jumpedRow = (start.row + end.row) / 2;
    int jumpedCol = (start.col + end.col) / 2;
    if (game->board[jumpedRow][jumpedCol].player == EMPTY) {
        return 0;
    }
    if (game->board[jumpedRow][jumpedCol].player == game->currentPlayer) {
        return 0;
    }
    return 1;
}

void makeMove(Game *game, Position start, Position end) {
    game->board[end.row][end.col] = game->board[start.row][start.col];
    game->board[start.row][start.col].player = EMPTY;
    if (end.row == 0 && game->board[end.row][end.col].player == RED) {
        game->board[end.row][end.col].king = 1;
    } else if (end.row == BOARD_SIZE - 1 && game->board[end.row][end.col].player == BLACK) {
        game->board[end.row][end.col].king = 1;
    }
}

int checkForWinner(Game *game) {
    int redCount = 0;
    int blackCount = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (game->board[i][j].player == RED) {
                redCount++;
            } else if (game->board[i][j].player == BLACK) {
                blackCount++;
            }
        }
    }
    if (redCount == 0) {
        return BLACK;
    } else if (blackCount == 0) {
        return RED;
    } else {
        return 0;
    }
}

int main() {
    Game game;
    initializeGame(&game);

    while (!game.gameOver) {
        printBoard(&game);

        Position start, end;
        printf("Player %d, enter your move (start row, start column, end row, end column): ", game.currentPlayer);
        scanf("%d %d %d %d", &start.row, &start.col, &end.row, &end.col);

        if (validMove(&game, start, end)) {
            makeMove(&game, start, end);
            if (jumpMove(&game, start, end)) {
                while (jumpMove(&game, end, end)) {
                    printf("Player %d, enter your next jump move (end row, end column): ", game.currentPlayer);
                    scanf("%d %d", &end.row, &end.col);
                    makeMove(&game, end, end);
                }
            }
        } else {
            printf("Invalid move. Please try again.\n");
        }

        int winner = checkForWinner(&game);
        if (winner != 0) {
            printf("Player %d wins!\n", winner);
            game.gameOver = 1;
        } else {
            game.currentPlayer = (game.currentPlayer == RED) ? BLACK : RED;
        }
    }

    return 0;
}