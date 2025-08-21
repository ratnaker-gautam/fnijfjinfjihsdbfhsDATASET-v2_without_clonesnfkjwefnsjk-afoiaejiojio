//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 5
#define NUM_PIECES 5

typedef struct {
    int row;
    int col;
} Position;

typedef struct {
    char symbol;
    Position position;
} Piece;

typedef struct {
    Piece pieces[NUM_PIECES];
    char board[BOARD_SIZE][BOARD_SIZE];
} Game;

void initializeGame(Game *game) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            game->board[i][j] = '.';
        }
    }

    for (int i = 0; i < NUM_PIECES; i++) {
        game->pieces[i].symbol = 'A' + i;
        game->pieces[i].position.row = i;
        game->pieces[i].position.col = i;
        game->board[i][i] = game->pieces[i].symbol;
    }
}

void printGame(Game *game) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", game->board[i][j]);
        }
        printf("\n");
    }
}

int movePiece(Game *game, Piece *piece, int row, int col) {
    if (row < 0 || row >= BOARD_SIZE || col < 0 || col >= BOARD_SIZE) {
        return -1;
    }

    if (game->board[row][col] != '.') {
        return -1;
    }

    game->board[piece->position.row][piece->position.col] = '.';
    game->board[row][col] = piece->symbol;
    piece->position.row = row;
    piece->position.col = col;
    return 0;
}

int main() {
    Game game;
    initializeGame(&game);
    printGame(&game);

    return 0;
}