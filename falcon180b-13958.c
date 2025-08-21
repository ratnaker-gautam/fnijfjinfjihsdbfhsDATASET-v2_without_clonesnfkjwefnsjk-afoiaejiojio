//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PLAYERS 10
#define MAX_NAME_LEN 20

typedef struct {
    char name[MAX_NAME_LEN];
    int score;
} Player;

Player players[MAX_PLAYERS];
int num_players;

void add_player(char* name) {
    strcpy(players[num_players].name, name);
    players[num_players].score = 0;
    num_players++;
}

void display_players() {
    printf("Players:\n");
    for (int i = 0; i < num_players; i++) {
        printf("%s: %d\n", players[i].name, players[i].score);
    }
}

void sort_players() {
    for (int i = 0; i < num_players - 1; i++) {
        for (int j = i + 1; j < num_players; j++) {
            if (players[i].score < players[j].score) {
                Player temp = players[i];
                players[i] = players[j];
                players[j] = temp;
            }
        }
    }
}

int main() {
    num_players = 0;
    add_player("Alice");
    add_player("Bob");
    add_player("Charlie");
    add_player("David");
    add_player("Eve");
    add_player("Frank");
    add_player("Grace");
    add_player("Heidi");
    add_player("Ivan");
    add_player("Judy");

    display_players();

    sort_players();

    display_players();

    return 0;
}