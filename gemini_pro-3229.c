//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: safe
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8
#define EMPTY 0
#define BLACK 1
#define WHITE 2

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
    int current_player;
} Game;

void init_board(Game *game) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            game->board[i][j].color = EMPTY;
        }
    }

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 0) {
                game->board[i][j].color = BLACK;
                game->board[i][j].position.row = i;
                game->board[i][j].position.col = j;
            }
        }
    }

    for (int i = BOARD_SIZE - 3; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 0) {
                game->board[i][j].color = WHITE;
                game->board[i][j].position.row = i;
                game->board[i][j].position.col = j;
            }
        }
    }

    game->current_player = BLACK;
}

void print_board(Game *game) {
    printf("  ");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i);
    }
    printf("\n");

    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i);
        for (int j = 0; j < BOARD_SIZE; j++) {
            switch (game->board[i][j].color) {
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

int is_valid_move(Game *game, Piece *piece, Position *to) {
    if (to->row < 0 || to->row >= BOARD_SIZE || to->col < 0 || to->col >= BOARD_SIZE) {
        return 0;
    }

    if (game->board[to->row][to->col].color != EMPTY) {
        return 0;
    }

    int diff_row = to->row - piece->position.row;
    int diff_col = to->col - piece->position.col;

    if (game->current_player == BLACK) {
        if (diff_row == -1 && diff_col == -1) {
            return 1;
        } else if (diff_row == -1 && diff_col == 1) {
            return 1;
        } else if (diff_row == -2 && diff_col == -2 && game->board[to->row + 1][to->col + 1].color == WHITE) {
            return 1;
        } else if (diff_row == -2 && diff_col == 2 && game->board[to->row + 1][to->col - 1].color == WHITE) {
            return 1;
        }
    } else {
        if (diff_row == 1 && diff_col == -1) {
            return 1;
        } else if (diff_row == 1 && diff_col == 1) {
            return 1;
        } else if (diff_row == 2 && diff_col == -2 && game->board[to->row - 1][to->col + 1].color == BLACK) {
            return 1;
        } else if (diff_row == 2 && diff_col == 2 && game->board[to->row - 1][to->col - 1].color == BLACK) {
            return 1;
        }
    }

    return 0;
}

void make_move(Game *game, Piece *piece, Position *to) {
    game->board[to->row][to->col] = *piece;
    game->board[piece->position.row][piece->position.col].color = EMPTY;
    piece->position = *to;

    if (abs(to->row - piece->position.row) == 2) {
        int jump_row = (to->row + piece->position.row) / 2;
        int jump_col = (to->col + piece->position.col) / 2;
        game->board[jump_row][jump_col].color = EMPTY;
    }

    if (to->row == 0 && piece->color == BLACK) {
        piece->color = WHITE;
    } else if (to->row == BOARD_SIZE - 1 && piece->color == WHITE) {
        piece->color = BLACK;
    }

    game->current_player = game->current_player == BLACK ? WHITE : BLACK;
}

int is_game_over(Game *game) {
    int black_count = 0;
    int white_count = 0;

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (game->board[i][j].color == BLACK) {
                black_count++;
            } else if (game->board[i][j].color == WHITE) {
                white_count++;
            }
        }
    }

    if (black_count == 0 || white_count == 0) {
        return 1;
    }

    return 0;
}

int main() {
    Game game;
    init_board(&game);

    while (!is_game_over(&game)) {
        print_board(&game);

        printf("Player %d's turn:\n", game.current_player);

        int from_row, from_col, to_row, to_col;
        printf("Enter the coordinates of the piece you want to move (row, col): ");
        scanf("%d %d", &from_row, &from_col);

        printf("Enter the coordinates of the square you want to move to (row, col): ");
        scanf("%d %d", &to_row, &to_col);

        Position from = {from_row, from_col};
        Position to = {to_row, to_col};

        if (is_valid_move(&game, &game.board[from_row][from_col], &to)) {
            make_move(&game, &game.board[from_row][from_col], &to);
        } else {
            printf("Invalid move!\n");
        }
    }

    print_board(&game);

    if (game.current_player == BLACK) {
        printf("White wins!\n");
    } else {
        printf("Black wins!\n");
    }

    return 0;
}