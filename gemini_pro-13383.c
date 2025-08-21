//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

#define BOARD_SIZE 8
#define EMPTY 0
#define BLACK 1
#define WHITE -1
#define KING 2

typedef struct {
    int row;
    int col;
} Position;

typedef struct {
    int color;
    bool is_king;
} Piece;

typedef struct {
    Piece board[BOARD_SIZE][BOARD_SIZE];
    bool is_black_turn;
} Game;

void initialize_game(Game *game) {
    for (int row = 0; row < BOARD_SIZE; row++) {
        for (int col = 0; col < BOARD_SIZE; col++) {
            if (row < 3 && (row + col) % 2 == 0) {
                game->board[row][col].color = BLACK;
                game->board[row][col].is_king = false;
            } else if (row >= 5 && (row + col) % 2 == 0) {
                game->board[row][col].color = WHITE;
                game->board[row][col].is_king = false;
            } else {
                game->board[row][col].color = EMPTY;
                game->board[row][col].is_king = false;
            }
        }
    }
    game->is_black_turn = true;
}

void print_board(Game *game) {
    printf("   ");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i);
    }
    printf("\n");
    for (int row = 0; row < BOARD_SIZE; row++) {
        printf("%d ", row);
        for (int col = 0; col < BOARD_SIZE; col++) {
            if (game->board[row][col].color == BLACK) {
                printf("B ");
            } else if (game->board[row][col].color == WHITE) {
                printf("W ");
            } else if (game->board[row][col].color == EMPTY) {
                printf("  ");
            }
        }
        printf("\n");
    }
}

bool is_valid_move(Game *game, Position from, Position to) {
    if (from.row < 0 || from.row >= BOARD_SIZE || from.col < 0 || from.col >= BOARD_SIZE) {
        return false;
    }
    if (to.row < 0 || to.row >= BOARD_SIZE || to.col < 0 || to.col >= BOARD_SIZE) {
        return false;
    }
    if (game->board[from.row][from.col].color == EMPTY) {
        return false;
    }
    if (game->is_black_turn && game->board[from.row][from.col].color == WHITE) {
        return false;
    }
    if (!game->is_black_turn && game->board[from.row][from.col].color == BLACK) {
        return false;
    }
    if (game->board[from.row][from.col].is_king) {
        if (abs(from.row - to.row) != abs(from.col - to.col)) {
            return false;
        }
    } else {
        if (game->is_black_turn) {
            if (from.row >= to.row) {
                return false;
            }
        } else {
            if (from.row <= to.row) {
                return false;
            }
        }
        if (abs(from.col - to.col) != 1) {
            return false;
        }
    }
    return true;
}

bool is_capture_move(Game *game, Position from, Position to) {
    if (!is_valid_move(game, from, to)) {
        return false;
    }
    if (abs(from.row - to.row) == 1 && abs(from.col - to.col) == 1) {
        return false;
    }
    int row_diff = (to.row - from.row) / 2;
    int col_diff = (to.col - from.col) / 2;
    return game->board[from.row + row_diff][from.col + col_diff].color != EMPTY;
}

void make_move(Game *game, Position from, Position to) {
    game->board[to.row][to.col] = game->board[from.row][from.col];
    game->board[from.row][from.col].color = EMPTY;
    if (abs(from.row - to.row) == 2 && game->board[to.row][to.col].is_king == false) {
        game->board[to.row][to.col].is_king = true;
    }
    if (game->board[to.row][to.col].color == BLACK && to.row == 0) {
        game->board[to.row][to.col].is_king = true;
    }
    if (game->board[to.row][to.col].color == WHITE && to.row == BOARD_SIZE - 1) {
        game->board[to.row][to.col].is_king = true;
    }
    if (is_capture_move(game, from, to)) {
        int row_diff = (to.row - from.row) / 2;
        int col_diff = (to.col - from.col) / 2;
        game->board[from.row + row_diff][from.col + col_diff].color = EMPTY;
    }
    game->is_black_turn = !game->is_black_turn;
}

bool is_game_over(Game *game) {
    bool has_black_moves = false;
    bool has_white_moves = false;
    for (int row = 0; row < BOARD_SIZE; row++) {
        for (int col = 0; col < BOARD_SIZE; col++) {
            if (game->board[row][col].color == BLACK) {
                if (is_valid_move(game, (Position){row, col}, (Position){row + 1, col + 1}) || is_valid_move(game, (Position){row, col}, (Position){row + 1, col - 1})) {
                    has_black_moves = true;
                }
            } else if (game->board[row][col].color == WHITE) {
                if (is_valid_move(game, (Position){row, col}, (Position){row - 1, col + 1}) || is_valid_move(game, (Position){row, col}, (Position){row - 1, col - 1})) {
                    has_white_moves = true;
                }
            }
        }
    }
    return !has_black_moves && !has_white_moves;
}

int get_winner(Game *game) {
    if (is_game_over(game) && game->is_black_turn) {
        return WHITE;
    } else if (is_game_over(game) && !game->is_black_turn) {
        return BLACK;
    } else {
        return EMPTY;
    }
}

int main() {
    Game game;
    initialize_game(&game);
    print_board(&game);
    while (!is_game_over(&game)) {
        Position from, to;
        printf("Enter the from position (row, col): ");
        scanf("%d %d", &from.row, &from.col);
        printf("Enter the to position (row, col): ");
        scanf("%d %d", &to.row, &to.col);
        if (is_valid_move(&game, from, to)) {
            make_move(&game, from, to);
            print_board(&game);
        } else {
            printf("Invalid move!\n");
        }
    }
    int winner = get_winner(&game);
    if (winner == BLACK) {
        printf("Black wins!\n");
    } else if (winner == WHITE) {
        printf("White wins!\n");
    } else {
        printf("Draw!\n");
    }
    return 0;
}