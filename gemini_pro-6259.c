//GEMINI-pro DATASET v1.0 Category: Game ; Style: protected
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 5

typedef struct {
    int x, y;
} Position;

typedef struct {
    char player;
    Position positions[BOARD_SIZE];
    int num_positions;
} Player;

typedef struct {
    Player players[2];
    char board[BOARD_SIZE][BOARD_SIZE];
} Game;

void init_game(Game *game) {
    game->players[0].player = 'X';
    game->players[0].num_positions = 0;
    game->players[1].player = 'O';
    game->players[1].num_positions = 0;

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            game->board[i][j] = ' ';
        }
    }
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
            printf("%c ", game->board[i][j]);
        }
        printf("\n");
    }
}

int check_winner(Game *game) {
    // Check rows
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (game->board[i][0] != ' ' && game->board[i][0] == game->board[i][1] && game->board[i][1] == game->board[i][2] && game->board[i][2] == game->board[i][3] && game->board[i][3] == game->board[i][4]) {
            return game->board[i][0] == 'X' ? 0 : 1;
        }
    }

    // Check columns
    for (int j = 0; j < BOARD_SIZE; j++) {
        if (game->board[0][j] != ' ' && game->board[0][j] == game->board[1][j] && game->board[1][j] == game->board[2][j] && game->board[2][j] == game->board[3][j] && game->board[3][j] == game->board[4][j]) {
            return game->board[0][j] == 'X' ? 0 : 1;
        }
    }

    // Check diagonals
    if (game->board[0][0] != ' ' && game->board[0][0] == game->board[1][1] && game->board[1][1] == game->board[2][2] && game->board[2][2] == game->board[3][3] && game->board[3][3] == game->board[4][4]) {
        return game->board[0][0] == 'X' ? 0 : 1;
    }

    if (game->board[0][4] != ' ' && game->board[0][4] == game->board[1][3] && game->board[1][3] == game->board[2][2] && game->board[2][2] == game->board[3][1] && game->board[3][1] == game->board[4][0]) {
        return game->board[0][4] == 'X' ? 0 : 1;
    }

    // Check for draw
    int num_empty_cells = 0;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (game->board[i][j] == ' ') {
                num_empty_cells++;
            }
        }
    }

    if (num_empty_cells == 0) {
        return -1;
    }

    return -2;
}

void player_move(Game *game, Player *player) {
    int x, y;

    do {
        printf("Player %c, enter your move (row, column): ", player->player);
        scanf("%d %d", &x, &y);
    } while (x < 0 || x >= BOARD_SIZE || y < 0 || y >= BOARD_SIZE || game->board[x][y] != ' ');

    player->positions[player->num_positions].x = x;
    player->positions[player->num_positions].y = y;
    player->num_positions++;

    game->board[x][y] = player->player;
}

int main() {
    Game game;
    int winner;

    init_game(&game);

    do {
        print_board(&game);

        player_move(&game, &game.players[0]);

        winner = check_winner(&game);

        if (winner != -2) {
            break;
        }

        print_board(&game);

        player_move(&game, &game.players[1]);

        winner = check_winner(&game);

    } while (winner == -2);

    print_board(&game);

    if (winner == -1) {
        printf("Draw\n");
    } else {
        printf("Player %c wins\n", game.players[winner].player);
    }

    return 0;
}