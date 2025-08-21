//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: complete
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8

typedef struct {
    int x;
    int y;
} Position;

typedef enum {
    EMPTY,
    BLACK,
    WHITE
} Piece;

typedef struct {
    Piece board[BOARD_SIZE][BOARD_SIZE];
    Piece turn;
    int black_pieces;
    int white_pieces;
} Game;

void init_game(Game *game) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 0) {
                game->board[i][j] = EMPTY;
            } else if (i < 3) {
                game->board[i][j] = BLACK;
            } else if (i > 4) {
                game->board[i][j] = WHITE;
            } else {
                game->board[i][j] = EMPTY;
            }
        }
    }
    game->turn = BLACK;
    game->black_pieces = 12;
    game->white_pieces = 12;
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
            switch (game->board[i][j]) {
                case EMPTY:
                    printf("  ");
                    break;
                case BLACK:
                    printf("B ");
                    break;
                case WHITE:
                    printf("W ");
                    break;
            }
        }
        printf("\n");
    }
}

int is_valid_move(Game *game, Position from, Position to) {
    if (game->board[from.x][from.y] == EMPTY) {
        return 0;
    }
    if (game->board[to.x][to.y] != EMPTY) {
        return 0;
    }
    if (game->turn == BLACK) {
        if (to.x - from.x != 1 && to.y - from.y != 1) {
            return 0;
        }
        if (game->board[to.x - 1][to.y - 1] == WHITE) {
            return 1;
        }
    } else if (game->turn == WHITE) {
        if (to.x - from.x != -1 && to.y - from.y != 1) {
            return 0;
        }
        if (game->board[to.x + 1][to.y - 1] == BLACK) {
            return 1;
        }
    }
    return 0;
}

void make_move(Game *game, Position from, Position to) {
    game->board[to.x][to.y] = game->board[from.x][from.y];
    game->board[from.x][from.y] = EMPTY;
    if (game->turn == BLACK) {
        if (to.x == 0) {
            game->board[to.x][to.y] = WHITE;
        }
        if (game->board[to.x - 1][to.y - 1] == WHITE) {
            game->board[to.x - 1][to.y - 1] = EMPTY;
            game->white_pieces--;
        }
    } else if (game->turn == WHITE) {
        if (to.x == BOARD_SIZE - 1) {
            game->board[to.x][to.y] = BLACK;
        }
        if (game->board[to.x + 1][to.y - 1] == BLACK) {
            game->board[to.x + 1][to.y - 1] = EMPTY;
            game->black_pieces--;
        }
    }
    game->turn = game->turn == BLACK ? WHITE : BLACK;
}

int is_game_over(Game *game) {
    if (game->black_pieces == 0) {
        return 1;
    }
    if (game->white_pieces == 0) {
        return 1;
    }
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (game->board[i][j] == BLACK) {
                if (is_valid_move(game, (Position){i, j}, (Position){i + 1, j + 1}) ||
                    is_valid_move(game, (Position){i, j}, (Position){i - 1, j + 1})) {
                    return 0;
                }
            } else if (game->board[i][j] == WHITE) {
                if (is_valid_move(game, (Position){i, j}, (Position){i + 1, j - 1}) ||
                    is_valid_move(game, (Position){i, j}, (Position){i - 1, j - 1})) {
                    return 0;
                }
            }
        }
    }
    return 1;
}

int main() {
    Game game;
    init_game(&game);
    print_board(&game);
    while (!is_game_over(&game)) {
        Position from, to;
        printf("Enter the position of the piece you want to move (row, column): ");
        scanf("%d %d", &from.x, &from.y);
        from.x--;
        from.y--;
        printf("Enter the position of the square you want to move to (row, column): ");
        scanf("%d %d", &to.x, &to.y);
        to.x--;
        to.y--;
        if (is_valid_move(&game, from, to)) {
            make_move(&game, from, to);
            print_board(&game);
        } else {
            printf("Invalid move\n");
        }
    }
    if (game.black_pieces == 0) {
        printf("White wins!\n");
    } else if (game.white_pieces == 0) {
        printf("Black wins!\n");
    } else {
        printf("Draw!\n");
    }
    return 0;
}