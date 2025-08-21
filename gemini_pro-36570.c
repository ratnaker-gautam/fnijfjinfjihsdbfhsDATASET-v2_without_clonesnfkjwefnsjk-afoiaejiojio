//GEMINI-pro DATASET v1.0 Category: Game ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 8

typedef enum {
    EMPTY,
    BLACK,
    WHITE
} Piece;

typedef struct {
    Piece board[BOARD_SIZE][BOARD_SIZE];
    int black_score;
    int white_score;
} Game;

void init_game(Game *game) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            game->board[i][j] = EMPTY;
        }
    }
    game->black_score = 0;
    game->white_score = 0;
}

void print_board(Game *game) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            switch (game->board[i][j]) {
                case EMPTY:
                    printf(" . ");
                    break;
                case BLACK:
                    printf(" X ");
                    break;
                case WHITE:
                    printf(" O ");
                    break;
            }
        }
        printf("\n");
    }
}

int is_valid_move(Game *game, int row, int col, Piece player) {
    if (row < 0 || row >= BOARD_SIZE || col < 0 || col >= BOARD_SIZE) {
        return 0;
    }
    if (game->board[row][col] != EMPTY) {
        return 0;
    }

    int num_flips = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) {
                continue;
            }
            int r = row + i;
            int c = col + j;
            while (r >= 0 && r < BOARD_SIZE && c >= 0 && c < BOARD_SIZE) {
                if (game->board[r][c] == player) {
                    num_flips += abs(r - row) + abs(c - col) - 1;
                    break;
                }
                else if (game->board[r][c] == EMPTY) {
                    break;
                }
                r += i;
                c += j;
            }
        }
    }

    return num_flips > 0;
}

void make_move(Game *game, int row, int col, Piece player) {
    if (!is_valid_move(game, row, col, player)) {
        return;
    }

    int num_flips = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) {
                continue;
            }
            int r = row + i;
            int c = col + j;
            while (r >= 0 && r < BOARD_SIZE && c >= 0 && c < BOARD_SIZE) {
                if (game->board[r][c] == player) {
                    for (int k = 0; k < num_flips; k++) {
                        game->board[row + i * k][col + j * k] = player;
                    }
                    break;
                }
                else if (game->board[r][c] == EMPTY) {
                    break;
                }
                r += i;
                c += j;
                num_flips++;
            }
        }
    }

    game->board[row][col] = player;
    if (player == BLACK) {
        game->black_score += num_flips + 1;
        game->white_score -= num_flips;
    }
    else {
        game->black_score -= num_flips;
        game->white_score += num_flips + 1;
    }
}

int get_winner(Game *game) {
    if (game->black_score > game->white_score) {
        return BLACK;
    }
    else if (game->black_score < game->white_score) {
        return WHITE;
    }
    else {
        return EMPTY;
    }
}

int main() {
    Game game;
    init_game(&game);

    int turn = BLACK;
    while (1) {
        print_board(&game);

        int row, col;
        printf("Player %s's turn (row, col): ", turn == BLACK ? "Black" : "White");
        scanf("%d %d", &row, &col);

        if (!is_valid_move(&game, row, col, turn)) {
            printf("Invalid move!\n");
            continue;
        }

        make_move(&game, row, col, turn);

        turn = turn == BLACK ? WHITE : BLACK;

        int winner = get_winner(&game);
        if (winner != EMPTY) {
            print_board(&game);
            printf("Player %s wins!\n", winner == BLACK ? "Black" : "White");
            break;
        }
    }

    return 0;
}