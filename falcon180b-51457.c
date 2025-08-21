//Falcon-180B DATASET v1.0 Category: Benchmarking ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_PLAYERS 10
#define MAX_NAME_LENGTH 20
#define MAX_ROUNDS 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    int score;
} Player;

void generateRandomName(char* name) {
    int length = rand() % MAX_NAME_LENGTH + 1;
    for (int i = 0; i < length; i++) {
        name[i] = rand() % 26 + 'a';
    }
    name[length] = '\0';
}

void printPlayer(const Player* player) {
    printf("Name: %s\nScore: %d\n", player->name, player->score);
}

int main() {
    srand(time(NULL));

    Player players[MAX_PLAYERS];
    for (int i = 0; i < MAX_PLAYERS; i++) {
        generateRandomName(players[i].name);
        players[i].score = 0;
    }

    int numPlayers = rand() % MAX_PLAYERS + 1;
    for (int i = 0; i < numPlayers; i++) {
        printf("Player %d joined the game.\n", i + 1);
    }

    int numRounds = rand() % MAX_ROUNDS + 1;
    printf("The game will have %d rounds.\n", numRounds);

    int currentRound = 1;
    while (currentRound <= numRounds) {
        int winner = rand() % numPlayers;
        printf("Round %d winner: Player %d\n", currentRound, winner + 1);
        players[winner].score++;

        currentRound++;
    }

    printf("Game over.\n");

    for (int i = 0; i < numPlayers; i++) {
        printPlayer(&players[i]);
    }

    return 0;
}