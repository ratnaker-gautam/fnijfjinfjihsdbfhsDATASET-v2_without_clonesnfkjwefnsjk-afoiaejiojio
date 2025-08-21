//Falcon-180B DATASET v1.0 Category: Temperature Converter ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_PLAYERS 4
#define MAX_NAME_LENGTH 20

struct Player {
    char name[MAX_NAME_LENGTH];
    int score;
};

struct Player players[MAX_PLAYERS];
int num_players;

void init_players() {
    num_players = 0;
    for (int i = 0; i < MAX_PLAYERS; i++) {
        strcpy(players[i].name, "");
        players[i].score = 0;
    }
}

void add_player(char* name) {
    if (num_players >= MAX_PLAYERS) {
        printf("Maximum number of players reached.\n");
        return;
    }

    strcpy(players[num_players].name, name);
    players[num_players].score = 0;
    num_players++;
}

void display_players() {
    printf("Players:\n");
    for (int i = 0; i < num_players; i++) {
        printf("%s: 0\n", players[i].name);
    }
}

int main() {
    init_players();

    int choice;
    while (1) {
        printf("1. Add Player\n2. Display Players\n3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char name[MAX_NAME_LENGTH];
                printf("Enter player name: ");
                scanf("%s", name);
                add_player(name);
                break;
            case 2:
                display_players();
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}