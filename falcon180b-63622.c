//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <stdbool.h>

#define MAX_PLAYERS 50
#define MAX_NAME_LENGTH 20
#define MAX_MESSAGE_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    int score;
} Player;

typedef struct {
    Player players[MAX_PLAYERS];
    int num_players;
} Game;

void init_game(Game *game) {
    game->num_players = 0;
}

bool add_player(Game *game, const char *name) {
    if (game->num_players >= MAX_PLAYERS) {
        return false;
    }

    Player *player = &game->players[game->num_players];
    strncpy(player->name, name, MAX_NAME_LENGTH);
    player->score = 0;

    game->num_players++;
    return true;
}

void print_scoreboard(const Game *game) {
    printf("Scoreboard:\n");
    for (int i = 0; i < game->num_players; i++) {
        printf("%d. %s (%d points)\n", i + 1, game->players[i].name, game->players[i].score);
    }
}

int main() {
    Game game;
    init_game(&game);

    char server_message[MAX_MESSAGE_LENGTH];
    while (true) {
        printf("Waiting for players to join...\n");
        fgets(server_message, MAX_MESSAGE_LENGTH, stdin);

        char *name = strtok(server_message, " ");
        if (name == NULL) {
            continue;
        }

        if (add_player(&game, name)) {
            sprintf(server_message, "Player %s joined the game!", name);
            send(server_message, strlen(server_message), 0);
        } else {
            sprintf(server_message, "Sorry, the game is full!");
            send(server_message, strlen(server_message), 0);
        }
    }

    return 0;
}