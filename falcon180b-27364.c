//Falcon-180B DATASET v1.0 Category: Error handling ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_PLAYERS 4
#define MAX_NAME_LEN 20
#define MIN_SCORE 0
#define MAX_SCORE 100
#define MIN_BID 1
#define MAX_BID 100

typedef struct {
    char name[MAX_NAME_LEN];
    int score;
    int bid;
} Player;

void init_player(Player* player, char* name) {
    strncpy(player->name, name, MAX_NAME_LEN);
    player->score = MIN_SCORE;
    player->bid = MIN_BID;
}

void print_player(Player player) {
    printf("Name: %s\n", player.name);
    printf("Score: %d\n", player.score);
    printf("Bid: %d\n", player.bid);
}

int main() {
    srand(time(NULL));

    Player players[MAX_PLAYERS];
    for (int i = 0; i < MAX_PLAYERS; i++) {
        char name[MAX_NAME_LEN];
        sprintf(name, "Player %d", i + 1);
        init_player(&players[i], name);
    }

    int num_players = rand() % MAX_PLAYERS + 1;
    for (int i = 0; i < num_players; i++) {
        int j = rand() % MAX_PLAYERS;
        while (players[j].score >= MAX_SCORE) {
            j = rand() % MAX_PLAYERS;
        }
        players[j].score += rand() % 11 + 1;
    }

    printf("Players:\n");
    for (int i = 0; i < MAX_PLAYERS; i++) {
        print_player(players[i]);
    }

    return 0;
}