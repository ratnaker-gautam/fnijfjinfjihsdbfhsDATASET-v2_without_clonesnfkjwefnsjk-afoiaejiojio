//Falcon-180B DATASET v1.0 Category: Game ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_PLAYERS 10
#define MAX_ROUNDS 5

typedef struct {
    char name[20];
    int score;
} Player;

void init_player(Player *player) {
    strcpy(player->name, "Player");
    player->score = 0;
}

int main() {
    srand(time(NULL));

    int num_players;
    printf("Enter number of players: ");
    scanf("%d", &num_players);

    if (num_players < 2 || num_players > MAX_PLAYERS) {
        printf("Invalid number of players.\n");
        return 1;
    }

    Player players[num_players];
    for (int i = 0; i < num_players; i++) {
        init_player(&players[i]);
    }

    int num_rounds;
    printf("Enter number of rounds: ");
    scanf("%d", &num_rounds);

    if (num_rounds < 1 || num_rounds > MAX_ROUNDS) {
        printf("Invalid number of rounds.\n");
        return 1;
    }

    int scores[num_players];
    memset(scores, 0, sizeof(scores));

    for (int round = 1; round <= num_rounds; round++) {
        printf("Round %d:\n", round);

        for (int i = 0; i < num_players; i++) {
            int roll = rand() % 6 + 1;
            scores[i] += roll;
            printf("%s rolled %d and scored %d points.\n", players[i].name, roll, roll);
        }

        printf("\n");
    }

    for (int i = 0; i < num_players; i++) {
        printf("%s scored %d points.\n", players[i].name, scores[i]);
    }

    return 0;
}