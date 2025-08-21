//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PLAYERS 10
#define MAX_TEAMS 2

typedef struct {
    char name[50];
    int score;
    int team;
} Player;

Player players[MAX_PLAYERS];
int num_players;

void init() {
    num_players = 0;
}

void add_player(char* name, int score, int team) {
    if (num_players >= MAX_PLAYERS) {
        printf("Error: Too many players!\n");
        return;
    }

    strcpy(players[num_players].name, name);
    players[num_players].score = score;
    players[num_players].team = team;

    num_players++;
}

void print_scores() {
    printf("Scores:\n");
    for (int i = 0; i < num_players; i++) {
        printf("%s (%d points): %d\n", players[i].name, players[i].score, players[i].team);
    }
}

int main() {
    init();

    add_player("Alice", 100, 0);
    add_player("Bob", 200, 1);
    add_player("Charlie", 300, 0);
    add_player("David", 400, 1);

    print_scores();

    return 0;
}