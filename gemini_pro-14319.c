//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8

typedef struct {
    int x, y;
} Position;

typedef struct {
    char type;
    int color;
    Position position;
} Piece;

typedef struct {
    Piece board[BOARD_SIZE][BOARD_SIZE];
    int active_player;
} Game;

void init_game(Game *game) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            game->board[i][j].type = ' ';
            game->board[i][j].color = 0;
            game->board[i][j].position.x = i;
            game->board[i][j].position.y = j;
        }
    }

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 0) {
                game->board[i][j].type = 'p';
                game->board[i][j].color = 1;
            }
        }
    }

    for (int i = BOARD_SIZE - 3; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 0) {
                game->board[i][j].type = 'p';
                game->board[i][j].color = 2;
            }
        }
    }

    game->active_player = 1;
}

void print_board(Game *game) {
    printf("  ");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i + 1);
    }
    printf("\n");

    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i + 1);
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", game->board[i][j].type);
        }
        printf("\n");
    }
}

int is_valid_move(Game *game, Position from, Position to) {
    Piece piece = game->board[from.x][from.y];

    if (piece.type == ' ') {
        return 0;
    }

    if (piece.color != game->active_player) {
        return 0;
    }

    int dx = to.x - from.x;
    int dy = to.y - from.y;

    if (piece.type == 'p') {
        if (game->active_player == 1) {
            if (dx != -1 || dy != -1) {
                return 0;
            }
        } else {
            if (dx != 1 || dy != 1) {
                return 0;
            }
        }
    } else if (piece.type == 'k') {
        if (abs(dx) != 1 || abs(dy) != 1) {
            return 0;
        }
    }

    if (game->board[to.x][to.y].type != ' ') {
        return 0;
    }

    return 1;
}

void make_move(Game *game, Position from, Position to) {
    Piece piece = game->board[from.x][from.y];

    game->board[to.x][to.y] = piece;
    game->board[from.x][from.y].type = ' ';

    if (piece.type == 'p' && (to.x == 0 || to.x == BOARD_SIZE - 1)) {
        piece.type = 'k';
    }

    game->active_player = 3 - game->active_player;
}

int is_game_over(Game *game) {
    int player1_pieces = 0;
    int player2_pieces = 0;

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            Piece piece = game->board[i][j];

            if (piece.type != ' ') {
                if (piece.color == 1) {
                    player1_pieces++;
                } else {
                    player2_pieces++;
                }
            }
        }
    }

    if (player1_pieces == 0 || player2_pieces == 0) {
        return 1;
    }

    return 0;
}

int main() {
    Game game;

    init_game(&game);

    while (!is_game_over(&game)) {
        print_board(&game);

        printf("Player %d's turn:\n", game.active_player);

        Position from, to;

        printf("Enter the coordinates of the piece you want to move (e.g. 1 2): ");
        scanf("%d %d", &from.x, &from.y);

        printf("Enter the coordinates of the square you want to move to (e.g. 3 4): ");
        scanf("%d %d", &to.x, &to.y);

        if (is_valid_move(&game, from, to)) {
            make_move(&game, from, to);
        } else {
            printf("Invalid move!\n");
        }
    }

    print_board(&game);

    if (game.active_player == 1) {
        printf("Player 2 wins!\n");
    } else {
        printf("Player 1 wins!\n");
    }

    return 0;
}