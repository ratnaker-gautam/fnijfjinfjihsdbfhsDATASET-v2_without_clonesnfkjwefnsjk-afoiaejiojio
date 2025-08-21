//Falcon-180B DATASET v1.0 Category: Binary search trees ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PLAYERS 10
#define MAX_NAME_LEN 20
#define MAX_MESSAGE_LEN 100

typedef struct Player Player;

struct Player {
    char name[MAX_NAME_LEN];
    int score;
};

typedef struct Game Game;

struct Game {
    Player players[MAX_PLAYERS];
    int num_players;
};

void init_game(Game* game) {
    game->num_players = 0;
}

void add_player(Game* game, const char* name) {
    if (game->num_players >= MAX_PLAYERS) {
        printf("Sorry, game is full.\n");
        return;
    }

    Player* player = &game->players[game->num_players];
    strncpy(player->name, name, MAX_NAME_LEN);
    player->score = 0;

    game->num_players++;
}

void start_game(Game* game) {
    printf("Starting game...\n");
}

void end_game(Game* game) {
    printf("Ending game...\n");
}

void send_message(Game* game, int sender_id, const char* message) {
    Player* sender = &game->players[sender_id];
    printf("%s: %s\n", sender->name, message);
}

int main() {
    Game game;
    init_game(&game);

    while (1) {
        printf("Commands: add_player, start_game, end_game, send_message\n");
        char command[MAX_MESSAGE_LEN];
        fgets(command, MAX_MESSAGE_LEN, stdin);

        char* token = strtok(command, " ");
        if (token == NULL) {
            continue;
        }

        if (strcmp(token, "add_player") == 0) {
            char name[MAX_NAME_LEN];
            fgets(name, MAX_NAME_LEN, stdin);
            add_player(&game, name);
        } else if (strcmp(token, "start_game") == 0) {
            start_game(&game);
        } else if (strcmp(token, "end_game") == 0) {
            end_game(&game);
        } else if (strcmp(token, "send_message") == 0) {
            int sender_id;
            fscanf(stdin, "%d", &sender_id);
            char message[MAX_MESSAGE_LEN];
            fgets(message, MAX_MESSAGE_LEN, stdin);
            send_message(&game, sender_id, message);
        }
    }

    return 0;
}