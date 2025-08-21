//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: systematic
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 8
#define BLACK 1
#define WHITE 2
#define EMPTY 0
#define MAX_MOVES 200

typedef struct {
    int x;
    int y;
} Move;

typedef struct {
    int board[BOARD_SIZE][BOARD_SIZE];
    int turn;
    int moves[MAX_MOVES];
    int num_moves;
} Game;

void init_game(Game *game) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if ((i + j) % 2 == 0) {
                if (i < 3) {
                    game->board[i][j] = BLACK;
                } else if (i > 4) {
                    game->board[i][j] = WHITE;
                } else {
                    game->board[i][j] = EMPTY;
                }
            } else {
                game->board[i][j] = EMPTY;
            }
        }
    }
    game->turn = BLACK;
    game->num_moves = 0;
}

void print_board(Game *game) {
    printf("  ");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%c ", 'a' + i);
    }
    printf("\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i + 1);
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (game->board[i][j] == BLACK) {
                printf("B ");
            } else if (game->board[i][j] == WHITE) {
                printf("W ");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

int valid_move(Game *game, Move move) {
    if (move.x < 0 || move.x >= BOARD_SIZE || move.y < 0 || move.y >= BOARD_SIZE) {
        return 0;
    }
    if (game->board[move.x][move.y] != EMPTY) {
        return 0;
    }
    return 1;
}

int make_move(Game *game, Move move) {
    if (!valid_move(game, move)) {
        return 0;
    }
    game->board[move.x][move.y] = game->turn;
    game->moves[game->num_moves++] = move.x * BOARD_SIZE + move.y;
    game->turn = game->turn == BLACK ? WHITE : BLACK;
    return 1;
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
    print_board(&game);
    while (!is_game_over(&game)) {
        Move move;
        printf("Enter your move (%c%d): ", 'a' + move.x, move.y + 1);
        scanf("%c%d", &move.x, &move.y);
        move.x--;
        move.y--;
        if (make_move(&game, move)) {
            print_board(&game);
        } else {
            printf("Invalid move!\n");
        }
    }
    if (game.turn == BLACK) {
        printf("White wins!\n");
    } else {
        printf("Black wins!\n");
    }
    return 0;
}