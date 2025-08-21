//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLAYERS 4
#define MAX_ROUNDS 10

typedef struct {
    char name[20];
    int score;
} player;

void init_players(player *players) {
    for (int i = 0; i < MAX_PLAYERS; i++) {
        players[i].score = 0;
        sprintf(players[i].name, "Player %d", i + 1);
    }
}

void print_players(player *players) {
    for (int i = 0; i < MAX_PLAYERS; i++) {
        printf("%s: %d\n", players[i].name, players[i].score);
    }
}

void play_round(player *players, int *round_number) {
    printf("Round %d\n", *round_number + 1);
    for (int i = 0; i < MAX_PLAYERS; i++) {
        printf("Player %d, roll the dice: ", i + 1);
        int roll = rand() % 6 + 1;
        printf("You rolled a %d\n", roll);
        players[i].score += roll;
    }
}

int main() {
    player players[MAX_PLAYERS];
    init_players(players);
    int round_number = 1;

    srand(time(NULL));

    while (round_number <= MAX_ROUNDS) {
        play_round(players, &round_number);
        print_players(players);
        printf("\n");
    }

    return 0;
}