//Falcon-180B DATASET v1.0 Category: Educational ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_PLAYERS 10
#define MAX_ROUNDS 10
#define MAX_NAME_LEN 20

typedef struct {
    char name[MAX_NAME_LEN];
    int score;
} player_t;

void init_player(player_t *player, char *name) {
    strcpy(player->name, name);
    player->score = 0;
}

void print_player(player_t *player) {
    printf("Name: %s\n", player->name);
    printf("Score: %d\n", player->score);
}

int main() {
    srand(time(NULL));

    // Initialize players
    player_t players[MAX_PLAYERS];
    for (int i = 0; i < MAX_PLAYERS; i++) {
        char name[MAX_NAME_LEN];
        sprintf(name, "Player %d", i + 1);
        init_player(&players[i], name);
    }

    // Simulate rounds
    int round = 1;
    while (round <= MAX_ROUNDS) {
        printf("Round %d:\n", round);
        for (int i = 0; i < MAX_PLAYERS; i++) {
            int score = rand() % 10 + 1;
            players[i].score += score;
        }
        round++;
    }

    // Print final scores
    printf("Final scores:\n");
    for (int i = 0; i < MAX_PLAYERS; i++) {
        print_player(&players[i]);
    }

    return 0;
}