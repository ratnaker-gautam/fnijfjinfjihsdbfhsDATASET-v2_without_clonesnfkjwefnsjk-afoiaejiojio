//Falcon-180B DATASET v1.0 Category: String manipulation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PLAYERS 10
#define MAX_NAME_LENGTH 20
#define MAX_MESSAGE_LENGTH 100

typedef struct player {
    char name[MAX_NAME_LENGTH];
    char message[MAX_MESSAGE_LENGTH];
} Player;

void init_player(Player* player) {
    strcpy(player->name, "Player");
    strcpy(player->message, "Hello, world!");
}

void print_player(const Player* player) {
    printf("Name: %s\nMessage: %s\n", player->name, player->message);
}

int main() {
    Player players[MAX_PLAYERS];
    int num_players = 0;

    while (num_players < MAX_PLAYERS) {
        printf("Enter player name (or type 'quit' to stop): ");
        char input[MAX_NAME_LENGTH];
        fgets(input, MAX_NAME_LENGTH, stdin);

        if (strcmp(input, "quit") == 0) {
            break;
        }

        strtok(input, " ");
        strcpy(players[num_players].name, input);
        init_player(&players[num_players]);
        num_players++;
    }

    printf("Players:\n");
    for (int i = 0; i < num_players; i++) {
        print_player(&players[i]);
    }

    char server_message[MAX_MESSAGE_LENGTH];
    while (1) {
        printf("Enter message to broadcast: ");
        fgets(server_message, MAX_MESSAGE_LENGTH, stdin);

        for (int i = 0; i < num_players; i++) {
            strcat(players[i].message, server_message);
        }
    }

    return 0;
}