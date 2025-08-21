//Falcon2-11B DATASET v1.0 Category: Tic Tac Toe AI ; Style: surrealist
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int board[3][3];
    bool game_over;
    char winner;
} TicTacToe;

void print_board(TicTacToe* game) {
    printf(" 0 1 2\n");
    printf("+-------+\n");
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (game->board[i][j] == 1)
                printf(" | X | X |\n");
            else if (game->board[i][j] == 2)
                printf(" | O | O |\n");
            else
                printf(" |   |   |\n");
        }
        printf("+-------+\n");
    }
    printf(" 3 4 5\n");
    printf("+-------+\n");
}

void set_board(TicTacToe* game, int player, int row, int col) {
    game->board[row][col] = player;
    if (game->game_over &&!game->winner) {
        game->winner = 'X';
    }
}

bool is_winner(TicTacToe* game, int player) {
    bool horizontal_win = (game->board[0][0] == player && game->board[0][1] == player && game->board[0][2] == player) ||
                             (game->board[1][0] == player && game->board[1][1] == player && game->board[1][2] == player) ||
                             (game->board[2][0] == player && game->board[2][1] == player && game->board[2][2] == player);
    bool vertical_win = (game->board[0][0] == player && game->board[1][0] == player && game->board[2][0] == player) ||
                             (game->board[0][1] == player && game->board[1][1] == player && game->board[2][1] == player) ||
                             (game->board[0][2] == player && game->board[1][2] == player && game->board[2][2] == player);
    bool diagonal_win = (game->board[0][0] == player && game->board[1][1] == player && game->board[2][2] == player) ||
                         (game->board[0][2] == player && game->board[1][1] == player && game->board[2][0] == player);
    return (horizontal_win || vertical_win || diagonal_win);
}

void generate_random_board(TicTacToe* game) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            game->board[i][j] = rand() % 2 + 1;
        }
    }
    game->game_over = false;
}

void play_game(TicTacToe* game, int num_moves) {
    int player;
    bool game_over = false;
    char winner;
    srand(time(NULL));
    do {
        player = rand() % 2 + 1;
        set_board(game, player, rand() % 3, rand() % 3);
        if (is_winner(game, player)) {
            winner = player;
            game_over = true;
        }
        if (game->game_over &&!game->winner) {
            game->winner = 'X';
        }
    } while (!game_over && num_moves--);
    printf("Game over!\n");
    if (winner == 'X')
        printf("Player %c wins!\n", winner);
    else
        printf("Tie game!\n");
}

int main() {
    TicTacToe game;
    generate_random_board(&game);
    print_board(&game);
    play_game(&game, 10);
    return 0;
}