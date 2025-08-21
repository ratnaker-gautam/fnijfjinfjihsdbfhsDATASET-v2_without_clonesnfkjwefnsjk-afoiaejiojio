//Code Llama-13B DATASET v1.0 Category: Tic Tac Toe AI ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_MOVES 9
#define MAX_GAMES 100

typedef struct {
    char board[3][3];
    int num_moves;
    int score;
} game_t;

void init_board(game_t *game) {
    memset(game->board, 0, sizeof(game->board));
    game->num_moves = 0;
    game->score = 0;
}

void print_board(game_t *game) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf("%c ", game->board[i][j]);
        }
        printf("\n");
    }
}

void make_move(game_t *game, char player) {
    int row, col;
    do {
        row = rand() % 3;
        col = rand() % 3;
    } while (game->board[row][col] != 0);
    game->board[row][col] = player;
    game->num_moves++;
}

int evaluate_board(game_t *game) {
    int score = 0;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (game->board[i][j] == 1) {
                score++;
            } else if (game->board[i][j] == 2) {
                score--;
            }
        }
    }
    return score;
}

void play_game(game_t *game) {
    init_board(game);
    while (game->num_moves < MAX_MOVES) {
        make_move(game, 1);
        if (evaluate_board(game) >= 3) {
            break;
        }
        make_move(game, 2);
        if (evaluate_board(game) <= -3) {
            break;
        }
    }
}

int main() {
    srand(time(NULL));
    game_t game;
    for (int i = 0; i < MAX_GAMES; i++) {
        play_game(&game);
        printf("Game %d: %d\n", i, game.score);
    }
    return 0;
}