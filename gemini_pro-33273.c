//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define BOARD_SIZE 8

typedef enum {
    EMPTY,
    BLACK,
    WHITE
} Piece;

typedef struct {
    Piece board[BOARD_SIZE][BOARD_SIZE];
    bool is_black_turn;
} Game;

void init_game(Game *game) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            game->board[i][j] = EMPTY;
        }
    }

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 0) {
                game->board[i][j] = BLACK;
            }
        }
    }

    for (int i = BOARD_SIZE - 3; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 0) {
                game->board[i][j] = WHITE;
            }
        }
    }

    game->is_black_turn = true;
}

void print_game(Game *game) {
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
                    printf("■ ");
                    break;
                case WHITE:
                    printf("○ ");
                    break;
            }
        }
        printf("\n");
    }
}

bool is_valid_move(Game *game, int from_row, int from_col, int to_row, int to_col) {
    if (from_row < 0 || from_row >= BOARD_SIZE || from_col < 0 || from_col >= BOARD_SIZE) {
        return false;
    }

    if (to_row < 0 || to_row >= BOARD_SIZE || to_col < 0 || to_col >= BOARD_SIZE) {
        return false;
    }

    if (game->board[from_row][from_col] == EMPTY) {
        return false;
    }

    if (game->is_black_turn) {
        if (game->board[from_row][from_col] == BLACK) {
            if (to_row - from_row == -1) {
                if (to_col - from_col == -1 || to_col - from_col == 1) {
                    if (game->board[to_row][to_col] == EMPTY) {
                        return true;
                    }
                }
            } else if (to_row - from_row == -2) {
                if (to_col - from_col == -2 && game->board[to_row - 1][to_col + 1] == WHITE) {
                    return true;
                } else if (to_col - from_col == 2 && game->board[to_row - 1][to_col - 1] == WHITE) {
                    return true;
                }
            }
        }
    } else {
        if (game->board[from_row][from_col] == WHITE) {
            if (to_row - from_row == 1) {
                if (to_col - from_col == -1 || to_col - from_col == 1) {
                    if (game->board[to_row][to_col] == EMPTY) {
                        return true;
                    }
                }
            } else if (to_row - from_row == 2) {
                if (to_col - from_col == -2 && game->board[to_row - 1][to_col + 1] == BLACK) {
                    return true;
                } else if (to_col - from_col == 2 && game->board[to_row - 1][to_col - 1] == BLACK) {
                    return true;
                }
            }
        }
    }

    return false;
}

void make_move(Game *game, int from_row, int from_col, int to_row, int to_col) {
    game->board[to_row][to_col] = game->board[from_row][from_col];
    game->board[from_row][from_col] = EMPTY;

    if (abs(to_row - from_row) == 2) {
        int captured_row = (to_row + from_row) / 2;
        int captured_col = (to_col + from_col) / 2;
        game->board[captured_row][captured_col] = EMPTY;
    }

    if (to_row == 0 || to_row == BOARD_SIZE - 1) {
        if (game->board[to_row][to_col] == BLACK) {
            game->board[to_row][to_col] = WHITE;
        } else {
            game->board[to_row][to_col] = BLACK;
        }
    }

    game->is_black_turn = !game->is_black_turn;
}

bool is_game_over(Game *game) {
    bool has_black_moves = false;
    bool has_white_moves = false;

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (game->board[i][j] == BLACK) {
                if (is_valid_move(game, i, j, i - 1, j - 1) ||
                    is_valid_move(game, i, j, i - 1, j + 1) ||
                    is_valid_move(game, i, j, i - 2, j - 2) ||
                    is_valid_move(game, i, j, i - 2, j + 2)) {
                    has_black_moves = true;
                }
            } else if (game->board[i][j] == WHITE) {
                if (is_valid_move(game, i, j, i + 1, j - 1) ||
                    is_valid_move(game, i, j, i + 1, j + 1) ||
                    is_valid_move(game, i, j, i + 2, j - 2) ||
                    is_valid_move(game, i, j, i + 2, j + 2)) {
                    has_white_moves = true;
                }
            }
        }
    }

    return !has_black_moves && !has_white_moves;
}

int main() {
    Game game;
    init_game(&game);

    while (!is_game_over(&game)) {
        print_game(&game);

        int from_row, from_col, to_row, to_col;

        if (game.is_black_turn) {
            printf("Black's turn: ");
        } else {
            printf("White's turn: ");
        }

        scanf("%d %d %d %d", &from_row, &from_col, &to_row, &to_col);

        from_row--;
        from_col--;
        to_row--;
        to_col--;

        if (is_valid_move(&game, from_row, from_col, to_row, to_col)) {
            make_move(&game, from_row, from_col, to_row, to_col);
        } else {
            printf("Invalid move!\n");
        }
    }

    print_game(&game);

    if (game.is_black_turn) {
        printf("White wins!\n");
    } else {
        printf("Black wins!\n");
    }

    return 0;
}