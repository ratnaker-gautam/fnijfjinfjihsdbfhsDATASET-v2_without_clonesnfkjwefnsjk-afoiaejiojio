//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define BOARD_SIZE 8

typedef enum {
    EMPTY,
    BLACK,
    WHITE
} piece_t;

typedef struct {
    piece_t piece;
    bool is_king;
} square_t;

typedef struct {
    square_t board[BOARD_SIZE][BOARD_SIZE];
    piece_t turn;
} game_state_t;

void init_game(game_state_t *game) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 0) {
                game->board[i][j].piece = EMPTY;
            } else if (i < 3) {
                game->board[i][j].piece = BLACK;
            } else if (i > 4) {
                game->board[i][j].piece = WHITE;
            } else {
                game->board[i][j].piece = EMPTY;
            }
            game->board[i][j].is_king = false;
        }
    }
    game->turn = BLACK;
}

void print_board(game_state_t *game) {
    printf("  ");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i);
    }
    printf("\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            switch (game->board[i][j].piece) {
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

bool is_valid_move(game_state_t *game, int from_row, int from_col, int to_row, int to_col) {
    if (game->board[from_row][from_col].piece == EMPTY) {
        return false;
    }
    if (game->turn == BLACK && game->board[from_row][from_col].piece == WHITE) {
        return false;
    }
    if (game->turn == WHITE && game->board[from_row][from_col].piece == BLACK) {
        return false;
    }
    if (to_row < 0 || to_row >= BOARD_SIZE || to_col < 0 || to_col >= BOARD_SIZE) {
        return false;
    }
    if (game->board[to_row][to_col].piece != EMPTY) {
        return false;
    }
    if (abs(to_row - from_row) == 1 && abs(to_col - from_col) == 1) {
        return true;
    }
    if (abs(to_row - from_row) == 2 && abs(to_col - from_col) == 2) {
        int jump_row = (from_row + to_row) / 2;
        int jump_col = (from_col + to_col) / 2;
        if (game->board[jump_row][jump_col].piece != EMPTY) {
            return true;
        }
    }
    return false;
}

void make_move(game_state_t *game, int from_row, int from_col, int to_row, int to_col) {
    game->board[to_row][to_col] = game->board[from_row][from_col];
    game->board[from_row][from_col].piece = EMPTY;
    if (to_row == 0 && game->board[to_row][to_col].piece == BLACK) {
        game->board[to_row][to_col].is_king = true;
    }
    if (to_row == BOARD_SIZE - 1 && game->board[to_row][to_col].piece == WHITE) {
        game->board[to_row][to_col].is_king = true;
    }
    if (abs(to_row - from_row) == 2 && abs(to_col - from_col) == 2) {
        int jump_row = (from_row + to_row) / 2;
        int jump_col = (from_col + to_col) / 2;
        game->board[jump_row][jump_col].piece = EMPTY;
    }
    game->turn = game->turn == BLACK ? WHITE : BLACK;
}

bool is_game_over(game_state_t *game) {
    bool has_black_moves = false;
    bool has_white_moves = false;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (game->board[i][j].piece == BLACK) {
                if (is_valid_move(game, i, j, i + 1, j + 1) || is_valid_move(game, i, j, i + 1, j - 1)) {
                    has_black_moves = true;
                }
                if (game->board[i][j].is_king && (is_valid_move(game, i, j, i - 1, j + 1) || is_valid_move(game, i, j, i - 1, j - 1))) {
                    has_black_moves = true;
                }
            } else if (game->board[i][j].piece == WHITE) {
                if (is_valid_move(game, i, j, i - 1, j + 1) || is_valid_move(game, i, j, i - 1, j - 1)) {
                    has_white_moves = true;
                }
                if (game->board[i][j].is_king && (is_valid_move(game, i, j, i + 1, j + 1) || is_valid_move(game, i, j, i + 1, j - 1))) {
                    has_white_moves = true;
                }
            }
        }
    }
    return !has_black_moves && !has_white_moves;
}

int main() {
    game_state_t game;
    init_game(&game);
    print_board(&game);
    while (!is_game_over(&game)) {
        int from_row, from_col, to_row, to_col;
        printf("Enter the coordinates of the square you want to move from (row, column): ");
        scanf("%d %d", &from_row, &from_col);
        printf("Enter the coordinates of the square you want to move to (row, column): ");
        scanf("%d %d", &to_row, &to_col);
        while (!is_valid_move(&game, from_row, from_col, to_row, to_col)) {
            printf("Invalid move. Please enter a valid move: ");
            scanf("%d %d", &from_row, &from_col);
            printf("Enter the coordinates of the square you want to move to (row, column): ");
            scanf("%d %d", &to_row, &to_col);
        }
        make_move(&game, from_row, from_col, to_row, to_col);
        print_board(&game);
    }
    if (game.turn == BLACK) {
        printf("White wins!\n");
    } else {
        printf("Black wins!\n");
    }
    return 0;
}