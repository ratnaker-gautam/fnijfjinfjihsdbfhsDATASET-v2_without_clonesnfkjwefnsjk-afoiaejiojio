//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3

typedef enum CellState { EMPTY, PLAYER_X, PLAYER_O } CellState;

typedef struct Cell {
    CellState state;
    int x;
    int y;
} Cell;

typedef struct Game {
    Cell board[BOARD_SIZE][BOARD_SIZE];
    CellState currentPlayer;
    int winner;
} Game;

void initializeGame(Game *game) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            game->board[i][j].state = EMPTY;
            game->board[i][j].x = i;
            game->board[i][j].y = j;
        }
    }

    game->currentPlayer = PLAYER_X;
    game->winner = 0;
}

void makeMove(Game *game, int x, int y) {
    if (game->board[x][y].state != EMPTY) {
        return;
    }

    game->board[x][y].state = game->currentPlayer;
    game->currentPlayer = (game->currentPlayer == PLAYER_X) ? PLAYER_O : PLAYER_X;
}

int checkWin(Game *game) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        // Check rows
        if (game->board[0][i].state == game->board[1][i].state &&
            game->board[0][i].state == game->board[2][i].state &&
            game->board[0][i].state != EMPTY) {
            return game->board[0][i].state;
        }

        // Check columns
        if (game->board[i][0].state == game->board[i][1].state &&
            game->board[i][0].state == game->board[i][2].state &&
            game->board[i][0].state != EMPTY) {
            return game->board[i][0].state;
        }
    }

    // Check diagonals
    if (game->board[0][0].state == game->board[1][1].state &&
        game->board[0][0].state == game->board[2][2].state &&
        game->board[0][0].state != EMPTY) {
        return game->board[0][0].state;
    }

    if (game->board[0][2].state == game->board[1][1].state &&
        game->board[0][2].state == game->board[2][0].state &&
        game->board[0][2].state != EMPTY) {
        return game->board[0][2].state;
    }

    // No winner
    return 0;
}

int main() {
    Game game;
    initializeGame(&game);

    // Play the game
    makeMove(&game, 1, 1);
    makeMove(&game, 0, 0);
    makeMove(&game, 2, 2);
    makeMove(&game, 1, 0);
    makeMove(&game, 2, 0);
    makeMove(&game, 0, 2);

    // Check if there is a winner
    if (checkWin(&game) != 0) {
        printf("Winner: %c\n", checkWin(&game));
    } else {
        printf("No winner\n");
    }

    return 0;
}