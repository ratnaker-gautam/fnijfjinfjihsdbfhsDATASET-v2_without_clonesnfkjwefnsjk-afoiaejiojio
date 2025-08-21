//Falcon-180B DATASET v1.0 Category: Game ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLAYERS 4
#define MAX_ROUNDS 5
#define MAX_POINTS 100

typedef struct {
    char name[20];
    int score;
} Player;

void initPlayers(Player players[]) {
    for (int i = 0; i < MAX_PLAYERS; i++) {
        sprintf(players[i].name, "Player %d", i + 1);
        players[i].score = 0;
    }
}

void playRound(Player players[], int round) {
    int winner = -1;
    int maxScore = -1;

    for (int i = 0; i < MAX_PLAYERS; i++) {
        if (players[i].score > maxScore) {
            maxScore = players[i].score;
            winner = i;
        }
    }

    if (winner!= -1) {
        printf("Round %d winner: %s with a score of %d\n", round, players[winner].name, maxScore);
        players[winner].score += 10;
    } else {
        printf("Round %d is a draw.\n", round);
    }
}

int main() {
    srand(time(NULL));

    Player players[MAX_PLAYERS];
    initPlayers(players);

    for (int round = 1; round <= MAX_ROUNDS; round++) {
        playRound(players, round);
    }

    printf("Final scores:\n");
    for (int i = 0; i < MAX_PLAYERS; i++) {
        printf("%s: %d\n", players[i].name, players[i].score);
    }

    return 0;
}