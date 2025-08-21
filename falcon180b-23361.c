//Falcon-180B DATASET v1.0 Category: Game ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_PLAYERS 4
#define MAX_ROUNDS 10
#define MAX_SCORE 100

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

void displayScores(Player players[]) {
    printf("Scores:\n");
    for (int i = 0; i < MAX_PLAYERS; i++) {
        printf("%s: %d\n", players[i].name, players[i].score);
    }
}

int main() {
    srand(time(NULL));

    Player players[MAX_PLAYERS];
    initPlayers(players);

    int numPlayers = rand() % MAX_PLAYERS + 1;
    printf("Number of players: %d\n", numPlayers);

    for (int i = 0; i < numPlayers; i++) {
        players[i].score = rand() % MAX_SCORE + 1;
    }

    int numRounds = rand() % MAX_ROUNDS + 1;
    printf("Number of rounds: %d\n", numRounds);

    for (int round = 1; round <= numRounds; round++) {
        printf("Round %d:\n", round);
        displayScores(players);

        int winner = rand() % numPlayers;
        players[winner].score += rand() % 11;

        printf("Winner: %s\n", players[winner].name);
    }

    return 0;
}