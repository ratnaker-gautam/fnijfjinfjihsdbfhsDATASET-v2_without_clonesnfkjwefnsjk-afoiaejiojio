//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>

#define BOARD_SIZE 8

typedef enum {
    EMPTY,
    RED,
    BLACK
} piece_t;

typedef struct {
    piece_t board[BOARD_SIZE][BOARD_SIZE];
    bool red_turn;
    int red_pieces;
    int black_pieces;
} game_state_t;

void init_game(game_state_t *game) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (i < 3) {
                game->board[i][j] = BLACK;
            } else if (i > 4) {
                game->board[i][j] = RED;
            } else {
                game->board[i][j] = EMPTY;
            }
        }
    }

    game->red_turn = true;
    game->red_pieces = 12;
    game->black_pieces = 12;
}

void print_board(game_state_t *game) {
    printf("  a b c d e f g h\n");
    printf(" +-----------------+\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d|", i + 1);
        for (int j = 0; j < BOARD_SIZE; j++) {
            switch (game->board[i][j]) {
                case EMPTY:
                    printf(" ");
                    break;
                case RED:
                    printf("R");
                    break;
                case BLACK:
                    printf("B");
                    break;
            }
        }
        printf("|\n");
    }
    printf(" +-----------------+\n");
}

bool is_valid_move(game_state_t *game, int from_row, int from_col, int to_row, int to_col) {
    if (from_row < 0 || from_row >= BOARD_SIZE ||
        from_col < 0 || from_col >= BOARD_SIZE ||
        to_row < 0 || to_row >= BOARD_SIZE ||
        to_col < 0 || to_col >= BOARD_SIZE) {
        return false;
    }

    if (game->board[from_row][from_col] == EMPTY) {
        return false;
    }

    if (game->red_turn) {
        if (game->board[from_row][from_col] == BLACK) {
            return false;
        }

        if (to_row - from_row == -1) {
            if (to_col - from_col == -1 || to_col - from_col == 1) {
                return true;
            }
        } else if (to_row - from_row == -2) {
            if ((to_col - from_col == -2 || to_col - from_col == 2) &&
                game->board[from_row + 1][from_col + (to_col - from_col) / 2] == BLACK) {
                return true;
            }
        }
    } else {
        if (game->board[from_row][from_col] == RED) {
            return false;
        }

        if (to_row - from_row == 1) {
            if (to_col - from_col == -1 || to_col - from_col == 1) {
                return true;
            }
        } else if (to_row - from_row == 2) {
            if ((to_col - from_col == -2 || to_col - from_col == 2) &&
                game->board[from_row - 1][from_col + (to_col - from_col) / 2] == RED) {
                return true;
            }
        }
    }

    return false;
}

void make_move(game_state_t *game, int from_row, int from_col, int to_row, int to_col) {
    if (!is_valid_move(game, from_row, from_col, to_row, to_col)) {
        return;
    }

    game->board[to_row][to_col] = game->board[from_row][from_col];
    game->board[from_row][from_col] = EMPTY;

    if (abs(to_row - from_row) == 2) {
        int jump_row = (from_row + to_row) / 2;
        int jump_col = (from_col + to_col) / 2;
        game->board[jump_row][jump_col] = EMPTY;

        if (game->red_turn) {
            game->black_pieces--;
        } else {
            game->red_pieces--;
        }
    }

    game->red_turn = !game->red_turn;
}

bool is_game_over(game_state_t *game) {
    if (game->red_pieces == 0 || game->black_pieces == 0) {
        return true;
    }

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (game->red_turn && game->board[i][j] == RED) {
                if (is_valid_move(game, i, j, i - 1, j - 1) ||
                    is_valid_move(game, i, j, i - 1, j + 1) ||
                    is_valid_move(game, i, j, i - 2, j - 2) ||
                    is_valid_move(game, i, j, i - 2, j + 2)) {
                    return false;
                }
            } else if (!game->red_turn && game->board[i][j] == BLACK) {
                if (is_valid_move(game, i, j, i + 1, j - 1) ||
                    is_valid_move(game, i, j, i + 1, j + 1) ||
                    is_valid_move(game, i, j, i + 2, j - 2) ||
                    is_valid_move(game, i, j, i + 2, j + 2)) {
                    return false;
                }
            }
        }
    }

    return true;
}

void get_input(game_state_t *game, char *input) {
    printf("Enter your move (e.g. a2 b3): ");
    scanf("%s", input);

    while (!is_valid_move(game, input[0] - 'a', input[1] - '1', input[3] - 'a', input[4] - '1')) {
        printf("Invalid move. Try again: ");
        scanf("%s", input);
    }
}

int main() {
    game_state_t game;
    init_game(&game);

    while (!is_game_over(&game)) {
        print_board(&game);

        char input[5];
        get_input(&game, input);

        int from_row = input[0] - 'a';
        int from_col = input[1] - '1';
        int to_row = input[3] - 'a';
        int to_col = input[4] - '1';

        make_move(&game, from_row, from_col, to_row, to_col);
    }

    print_board(&game);

    if (game.red_pieces == 0) {
        printf("Black wins!\n");
    } else {
        printf("Red wins!\n");
    }

    return 0;
}