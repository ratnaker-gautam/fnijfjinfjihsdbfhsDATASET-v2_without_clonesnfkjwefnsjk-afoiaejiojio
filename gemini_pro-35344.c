//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8
#define WHITE 1
#define BLACK 2
#define EMPTY 0

typedef struct {
    int row;
    int col;
} Position;

typedef struct {
    int color;
    Position position;
} Piece;

typedef struct {
    Piece board[BOARD_SIZE][BOARD_SIZE];
    int turn;
    int winner;
} Game;

void initGame(Game *game) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            game->board[i][j].color = EMPTY;
            game->board[i][j].position.row = i;
            game->board[i][j].position.col = j;
        }
    }

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 1) {
                game->board[i][j].color = BLACK;
            }
        }
    }

    for (int i = BOARD_SIZE - 3; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 1) {
                game->board[i][j].color = WHITE;
            }
        }
    }

    game->turn = WHITE;
    game->winner = EMPTY;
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
            switch (game->board[i][j].color) {
                case WHITE:
                    printf("W ");
                    break;
                case BLACK:
                    printf("B ");
                    break;
                case EMPTY:
                    printf("  ");
                    break;
            }
        }
        printf("\n");
    }
}

int isValidMove(Game *game, Position from, Position to) {
    int fromColor = game->board[from.row][from.col].color;
    int toColor = game->board[to.row][to.col].color;

    if (fromColor == EMPTY || toColor != EMPTY) {
        return 0;
    }

    int diffRow = abs(from.row - to.row);
    int diffCol = abs(from.col - to.col);

    if (diffRow == 1 && diffCol == 1) {
        return 1;
    } else if (diffRow == 2 && diffCol == 2) {
        int midRow = (from.row + to.row) / 2;
        int midCol = (from.col + to.col) / 2;
        if (game->board[midRow][midCol].color == game->turn * -1) {
            return 1;
        }
    }

    return 0;
}

void makeMove(Game *game, Position from, Position to) {
    int diffRow = abs(from.row - to.row);
    int diffCol = abs(from.col - to.col);

    if (diffRow == 2 && diffCol == 2) {
        int midRow = (from.row + to.row) / 2;
        int midCol = (from.col + to.col) / 2;
        game->board[midRow][midCol].color = EMPTY;
    }

    game->board[to.row][to.col].color = game->board[from.row][from.col].color;
    game->board[from.row][from.col].color = EMPTY;

    if (to.row == 0 || to.row == BOARD_SIZE - 1) {
        game->board[to.row][to.col].color = game->turn * 3;
    }

    game->turn *= -1;
}

int checkWinner(Game *game) {
    int whiteCount = 0;
    int blackCount = 0;

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (game->board[i][j].color == WHITE) {
                whiteCount++;
            } else if (game->board[i][j].color == BLACK) {
                blackCount++;
            }
        }
    }

    if (whiteCount == 0) {
        return BLACK;
    } else if (blackCount == 0) {
        return WHITE;
    } else {
        return EMPTY;
    }
}

int main() {
    Game game;
    initGame(&game);

    while (game.winner == EMPTY) {
        printBoard(&game);

        Position from;
        Position to;

        printf("Player %d's turn:\n", game.turn);
        printf("Enter the row and column of the piece you want to move from (e.g. 0 0): ");
        scanf("%d %d", &from.row, &from.col);

        printf("Enter the row and column of the piece you want to move to (e.g. 1 1): ");
        scanf("%d %d", &to.row, &to.col);

        if (isValidMove(&game, from, to)) {
            makeMove(&game, from, to);
        } else {
            printf("Invalid move!\n");
        }

        game.winner = checkWinner(&game);
    }

    printBoard(&game);

    if (game.winner == WHITE) {
        printf("White wins!\n");
    } else if (game.winner == BLACK) {
        printf("Black wins!\n");
    }

    return 0;
}