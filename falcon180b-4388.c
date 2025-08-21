//Falcon-180B DATASET v1.0 Category: String manipulation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

#define MAX_PLAYERS 10
#define MAX_MESSAGE_LENGTH 100

typedef struct {
    char name[20];
    int score;
} Player;

Player players[MAX_PLAYERS];
int num_players = 0;

void print_players() {
    printf("Players:\n");
    for (int i = 0; i < num_players; i++) {
        printf("%s - Score: %d\n", players[i].name, players[i].score);
    }
}

void add_player(char* name) {
    strcpy(players[num_players].name, name);
    players[num_players].score = 0;
    num_players++;
}

int main() {
    char message[MAX_MESSAGE_LENGTH];
    while (true) {
        printf("Enter a message: ");
        fgets(message, MAX_MESSAGE_LENGTH, stdin);
        char* token = strtok(message, " ");
        if (token == NULL) {
            continue;
        }
        if (strcmp(token, "/addplayer") == 0) {
            char* name = strtok(NULL, " ");
            if (name == NULL) {
                printf("Invalid player name.\n");
                continue;
            }
            add_player(name);
            printf("Player added: %s\n", name);
        } else if (strcmp(token, "/score") == 0) {
            int score;
            char* player_name = strtok(NULL, " ");
            if (player_name == NULL) {
                printf("Invalid player name.\n");
                continue;
            }
            for (int i = 0; i < num_players; i++) {
                if (strcmp(players[i].name, player_name) == 0) {
                    score = atoi(strtok(NULL, " "));
                    players[i].score += score;
                    printf("%s's score updated: %d\n", player_name, players[i].score);
                    break;
                }
            }
        } else if (strcmp(token, "/leaderboard") == 0) {
            print_players();
        } else {
            printf("Invalid command.\n");
        }
    }
    return 0;
}