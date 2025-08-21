//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BOARD_SIZE 8
#define EMPTY 0
#define BLACK 1
#define WHITE 2

typedef struct {
    int row;
    int col;
} Move;

typedef struct {
    int board[BOARD_SIZE][BOARD_SIZE];
    int turn; // 1 for black, 2 for white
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

int is_valid_move(Game *game, Move move) {
    int row = move.row;
    int col = move.col;
    if (row < 0 || row >= BOARD_SIZE || col < 0 || col >= BOARD_SIZE) {
        return 0;
    }
    if (game->board[row][col] != EMPTY) {
        return 0;
    }
    int opp_color = game->turn == BLACK ? WHITE : BLACK;
    if (abs(row - game->board[row][col]) != 2 || abs(col - game->board[row][col]) != 2) {
        return 0;
    }
    if ((row > game->board[row][col] && col > game->board[row][col]) || (row < game->board[row][col] && col < game->board[row][col])) {
        return 0;
    }
    return game->board[row - (row - game->board[row][col]) / 2][col - (col - game->board[row][col]) / 2] == opp_color;
}

void make_move(Game *game, Move move) {
    int row = move.row;
    int col = move.col;
    game->board[row][col] = game->turn;
    game->board[row - (row - game->board[row][col]) / 2][col - (col - game->board[row][col]) / 2] = EMPTY;
    game->turn = game->turn == BLACK ? WHITE : BLACK;
}

int is_game_over(Game *game) {
    int black_count = 0;
    int white_count = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (game->board[i][j] == BLACK) {
                black_count++;
            } else if (game->board[i][j] == WHITE) {
                white_count++;
            }
        }
    }
    return black_count == 0 || white_count == 0;
}

int main() {
    Game game;
    init_game(&game);

    while (!is_game_over(&game)) {
        print_board(&game);
        printf("It is %s's turn.\n", game.turn == BLACK ? "black" : "white");

        Move move;
        scanf("%d %d", &move.row, &move.col);

        while (!is_valid_move(&game, move)) {
            printf("Invalid move. Please try again.\n");
            scanf("%d %d", &move.row, &move.col);
        }

        make_move(&game, move);
    }

    print_board(&game);
    if (game.turn == BLACK) {
        printf("White wins!\n");
    } else {
        printf("Black wins!\n");
    }

    return 0;
}