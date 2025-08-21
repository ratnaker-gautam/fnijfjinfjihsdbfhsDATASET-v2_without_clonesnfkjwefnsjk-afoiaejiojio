//Falcon2-11B DATASET v1.0 Category: Table Game ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Player {
    char name[50];
    int score;
};

struct Game {
    char name[50];
    int max_players;
    int current_players;
    struct Player players[100];
};

struct Game create_game(const char *name, int max_players) {
    struct Game game;
    strcpy(game.name, name);
    game.max_players = max_players;
    game.current_players = 0;
    memset(game.players, 0, sizeof(game.players));
    return game;
}

void add_player(struct Game *game, const char *name) {
    if (game->current_players >= game->max_players) {
        fprintf(stderr, "Game is full\n");
        return;
    }
    strcpy(game->players[game->current_players].name, name);
    game->current_players++;
}

void remove_player(struct Game *game, const char *name) {
    int index = -1;
    for (int i = 0; i < game->current_players; i++) {
        if (strcmp(game->players[i].name, name) == 0) {
            index = i;
            break;
        }
    }
    if (index == -1) {
        fprintf(stderr, "Player not found\n");
        return;
    }
    for (int i = index; i < game->current_players - 1; i++) {
        strcpy(game->players[i].name, game->players[i + 1].name);
    }
    game->current_players--;
}

void display_players(struct Game *game) {
    printf("Game: %s\n", game->name);
    printf("Players:\n");
    for (int i = 0; i < game->current_players; i++) {
        printf("%s: %d\n", game->players[i].name, game->players[i].score);
    }
    printf("------------------------------\n");
}

void play_game(struct Game *game) {
    char input[50];
    printf("Enter a player name: ");
    scanf("%s", input);
    add_player(game, input);
    display_players(game);
    while (1) {
        printf("Enter a player name: ");
        scanf("%s", input);
        if (strcmp(input, "quit") == 0) {
            break;
        }
        add_player(game, input);
        display_players(game);
    }
    remove_player(game, "quit");
    display_players(game);
}

int main(int argc, char *argv[]) {
    struct Game game = create_game("Table Game", 5);
    play_game(&game);
    return 0;
}