//GEMINI-pro DATASET v1.0 Category: Game ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LENGTH 32
#define MAX_PLAYERS 4

typedef struct {
    char name[MAX_NAME_LENGTH];
    int score;
} player_t;

typedef struct {
    player_t players[MAX_PLAYERS];
    int num_players;
    int current_player;
} game_t;

void init_game(game_t *game) {
    game->num_players = 0;
    game->current_player = 0;
}

void add_player(game_t *game, const char *name) {
    if (game->num_players >= MAX_PLAYERS) {
        printf("Error: Too many players\n");
        return;
    }

    strcpy(game->players[game->num_players].name, name);
    game->players[game->num_players].score = 0;
    game->num_players++;
}

void print_game(const game_t *game) {
    printf("Players:\n");
    for (int i = 0; i < game->num_players; i++) {
        printf("  %s: %d\n", game->players[i].name, game->players[i].score);
    }
    printf("Current player: %s\n", game->players[game->current_player].name);
}

void roll_dice(game_t *game) {
    int dice1 = rand() % 6 + 1;
    int dice2 = rand() % 6 + 1;

    printf("%s rolled %d and %d\n", game->players[game->current_player].name, dice1, dice2);

    game->players[game->current_player].score += dice1 + dice2;

    game->current_player = (game->current_player + 1) % game->num_players;
}

int main() {
    srand(time(NULL));

    game_t game;
    init_game(&game);

    add_player(&game, "Alice");
    add_player(&game, "Bob");
    add_player(&game, "Carol");
    add_player(&game, "Dave");

    print_game(&game);

    for (int i = 0; i < 10; i++) {
        roll_dice(&game);
    }

    print_game(&game);

    return 0;
}