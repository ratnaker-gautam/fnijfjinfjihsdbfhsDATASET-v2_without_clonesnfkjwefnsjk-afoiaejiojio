//GEMINI-pro DATASET v1.0 Category: Terminal Based Game ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define BOARD_SIZE 10
#define MAX_PLAYERS 4

typedef struct {
    int x, y;
    char symbol;
} Player;

typedef struct {
    Player players[MAX_PLAYERS];
    int num_players;
    char board[BOARD_SIZE][BOARD_SIZE];
} Game;

void init_game(Game *game) {
    int i, j;

    // Initialize the board
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            game->board[i][j] = ' ';
        }
    }

    // Initialize the players
    game->num_players = 0;
    for (i = 0; i < MAX_PLAYERS; i++) {
        game->players[i].x = -1;
        game->players[i].y = -1;
        game->players[i].symbol = 'A' + i;
    }
}

void print_board(Game *game) {
    int i, j;

    printf("  ");
    for (i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i);
    }
    printf("\n");

    for (i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i);
        for (j = 0; j < BOARD_SIZE; j++) {
            printf("%c ", game->board[i][j]);
        }
        printf("\n");
    }
}

int get_player_index(Game *game, char symbol) {
    int i;

    for (i = 0; i < game->num_players; i++) {
        if (game->players[i].symbol == symbol) {
            return i;
        }
    }

    return -1;
}

int is_valid_move(Game *game, int player_index, int x, int y) {
    if (x < 0 || x >= BOARD_SIZE || y < 0 || y >= BOARD_SIZE) {
        return 0;
    }

    if (game->board[x][y] != ' ') {
        return 0;
    }

    return 1;
}

void make_move(Game *game, int player_index, int x, int y) {
    game->board[x][y] = game->players[player_index].symbol;
}

int check_for_winner(Game *game) {
    int i, j;

    // Check for horizontal wins
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE - 3; j++) {
            if (game->board[i][j] == game->board[i][j + 1] &&
                game->board[i][j] == game->board[i][j + 2] &&
                game->board[i][j] == game->board[i][j + 3]) {
                return get_player_index(game, game->board[i][j]);
            }
        }
    }

    // Check for vertical wins
    for (j = 0; j < BOARD_SIZE; j++) {
        for (i = 0; i < BOARD_SIZE - 3; i++) {
            if (game->board[i][j] == game->board[i + 1][j] &&
                game->board[i][j] == game->board[i + 2][j] &&
                game->board[i][j] == game->board[i + 3][j]) {
                return get_player_index(game, game->board[i][j]);
            }
        }
    }

    // Check for diagonal wins
    for (i = 0; i < BOARD_SIZE - 3; i++) {
        for (j = 0; j < BOARD_SIZE - 3; j++) {
            if (game->board[i][j] == game->board[i + 1][j + 1] &&
                game->board[i][j] == game->board[i + 2][j + 2] &&
                game->board[i][j] == game->board[i + 3][j + 3]) {
                return get_player_index(game, game->board[i][j]);
            }
        }
    }

    for (i = 0; i < BOARD_SIZE - 3; i++) {
        for (j = BOARD_SIZE - 1; j >= 3; j--) {
            if (game->board[i][j] == game->board[i + 1][j - 1] &&
                game->board[i][j] == game->board[i + 2][j - 2] &&
                game->board[i][j] == game->board[i + 3][j - 3]) {
                return get_player_index(game, game->board[i][j]);
            }
        }
    }

    return -1;
}

int main() {
    Game game;
    int player_index, x, y;
    char input[10];

    srand(time(NULL));

    init_game(&game);

    while (1) {
        // Get the current player's index
        player_index = game.num_players;

        // Get the player's move
        printf("Player %c, enter your move (x, y): ", game.players[player_index].symbol);
        scanf("%s", input);
        x = atoi(strtok(input, ","));
        y = atoi(strtok(NULL, ","));

        // Validate the move
        if (!is_valid_move(&game, player_index, x, y)) {
            printf("Invalid move. Please try again.\n");
            continue;
        }

        // Make the move
        make_move(&game, player_index, x, y);

        // Check for a winner
        player_index = check_for_winner(&game);
        if (player_index != -1) {
            printf("Player %c wins!\n", game.players[player_index].symbol);
            break;
        }

        // Increment the number of players
        game.num_players++;

        // Print the board
        print_board(&game);
    }

    return 0;
}