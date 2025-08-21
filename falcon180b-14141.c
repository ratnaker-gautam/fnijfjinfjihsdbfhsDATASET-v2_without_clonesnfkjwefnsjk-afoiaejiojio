//Falcon-180B DATASET v1.0 Category: Table Game ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLAYERS 4
#define MAX_ROUNDS 5

typedef struct {
    char name[20];
    int score;
} player;

void init_players(player players[]) {
    for (int i = 0; i < MAX_PLAYERS; i++) {
        strcpy(players[i].name, "Player ");
        sprintf(&players[i].name[8], "%d", i + 1);
        players[i].score = 0;
    }
}

void print_scoreboard(player players[]) {
    printf("\nScoreboard:\n");
    for (int i = 0; i < MAX_PLAYERS; i++) {
        printf("%s: %d\n", players[i].name, players[i].score);
    }
}

void roll_dice(int *dice) {
    *dice = rand() % 6 + 1;
}

int main() {
    srand(time(NULL));
    player players[MAX_PLAYERS];
    init_players(players);
    int round = 1;
    while (round <= MAX_ROUNDS) {
        printf("\nRound %d:\n", round);
        for (int i = 0; i < MAX_PLAYERS; i++) {
            int dice1, dice2;
            roll_dice(&dice1);
            roll_dice(&dice2);
            players[i].score += dice1 + dice2;
            printf("%s rolled %d + %d = %d\n", players[i].name, dice1, dice2, dice1 + dice2);
        }
        print_scoreboard(players);
        round++;
    }
    return 0;
}