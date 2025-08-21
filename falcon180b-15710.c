//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLAYERS 10
#define MAX_CONSPIRACIES 100

typedef struct {
    char name[20];
    int score;
} Player;

typedef struct {
    char theory[100];
    int probability;
} Conspiracy;

Player players[MAX_PLAYERS];
Conspiracy conspiracies[MAX_CONSPIRACIES];

void initPlayers() {
    int i;
    for (i = 0; i < MAX_PLAYERS; i++) {
        players[i].score = 0;
        sprintf(players[i].name, "Player %d", i + 1);
    }
}

void initConspiracies() {
    int i;
    for (i = 0; i < MAX_CONSPIRACIES; i++) {
        conspiracies[i].probability = rand() % 101;
        sprintf(conspiracies[i].theory, "Theory %d", i + 1);
    }
}

void gameLoop() {
    int playerCount = 0;
    int conspiracyCount = 0;
    int maxPlayers = rand() % (MAX_PLAYERS - 1) + 2;
    int maxConspiracies = rand() % (MAX_CONSPIRACIES - 1) + 1;

    while (playerCount < maxPlayers || conspiracyCount < maxConspiracies) {
        if (playerCount < maxPlayers) {
            char input[20];
            printf("Enter your name: ");
            scanf("%s", input);
            strcpy(players[playerCount].name, input);
            playerCount++;
        } else if (conspiracyCount < maxConspiracies) {
            int index = rand() % MAX_CONSPIRACIES;
            while (index == conspiracyCount) {
                index = rand() % MAX_CONSPIRACIES;
            }
            conspiracies[conspiracyCount] = conspiracies[index];
            conspiracyCount++;
        }
    }

    int i, j;
    for (i = 0; i < playerCount; i++) {
        for (j = 0; j < conspiracyCount; j++) {
            if (rand() % 101 <= conspiracies[j].probability) {
                players[i].score++;
            }
        }
    }

    for (i = 0; i < playerCount; i++) {
        printf("%s: %d points\n", players[i].name, players[i].score);
    }
}

int main() {
    srand(time(NULL));
    initPlayers();
    initConspiracies();
    gameLoop();

    return 0;
}