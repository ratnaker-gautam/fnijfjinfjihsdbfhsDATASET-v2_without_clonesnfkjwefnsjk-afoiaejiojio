//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position position;
    int color; // 0 for black, 1 for white
} Piece;

typedef struct {
    Piece board[8][8];
    int turn; // 0 for black, 1 for white
} Game;

void init_game(Game *game) {
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            game->board[i][j].position.x = i;
            game->board[i][j].position.y = j;
            game->board[i][j].color = -1; // -1 for empty
        }
    }

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 8; j++) {
            if ((i + j) % 2 == 0) {
                game->board[i][j].color = 0; // black
            }
        }
    }

    for (int i = 5; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if ((i + j) % 2 == 0) {
                game->board[i][j].color = 1; // white
            }
        }
    }

    game->turn = 0; // black's turn
}

void print_board(Game *game) {
    printf("  a b c d e f g h\n");
    for (int i = 0; i < 8; i++) {
        printf("%d ", i + 1);
        for (int j = 0; j < 8; j++) {
            if (game->board[i][j].color == -1) {
                printf(" ");
            } else if (game->board[i][j].color == 0) {
                printf("b");
            } else if (game->board[i][j].color == 1) {
                printf("w");
            }
        }
        printf("\n");
    }
}

int valid_move(Game *game, Position from, Position to) {
    int dx = to.x - from.x;
    int dy = to.y - from.y;

    if (game->board[from.x][from.y].color == -1) {
        return 0; // cannot move from an empty square
    }

    if (game->turn == 0) { // black's turn
        if (game->board[from.x][from.y].color != 0) {
            return 0; // black can only move black pieces
        }

        if (dx != -1 && dx != 1) {
            return 0; // black pieces can only move diagonally forward
        }

        if (dy != -1) {
            return 0; // black pieces can only move forward
        }

        if (game->board[to.x][to.y].color != -1) {
            return 0; // cannot move to a square that is not empty
        }
    } else { // white's turn
        if (game->board[from.x][from.y].color != 1) {
            return 0; // white can only move white pieces
        }

        if (dx != -1 && dx != 1) {
            return 0; // white pieces can only move diagonally forward
        }

        if (dy != 1) {
            return 0; // white pieces can only move forward
        }

        if (game->board[to.x][to.y].color != -1) {
            return 0; // cannot move to a square that is not empty
        }
    }

    return 1;
}

int make_move(Game *game, Position from, Position to) {
    if (!valid_move(game, from, to)) {
        return 0; // invalid move
    }

    game->board[to.x][to.y] = game->board[from.x][from.y];
    game->board[from.x][from.y].color = -1;

    game->turn = 1 - game->turn; // switch turns

    return 1; // valid move
}

int main() {
    Game game;
    init_game(&game);

    while (1) {
        print_board(&game);

        Position from, to;
        printf("Enter the from position (e.g. a1): ");
        scanf("%c%c", &from.x, &from.y);
        printf("Enter the to position (e.g. b2): ");
        scanf("%c%c", &to.x, &to.y);

        if (make_move(&game, from, to)) {
            printf("Move successful!\n");
        } else {
            printf("Invalid move!\n");
        }
    }

    return 0;
}