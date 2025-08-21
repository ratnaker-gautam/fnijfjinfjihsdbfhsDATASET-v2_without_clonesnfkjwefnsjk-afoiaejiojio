//MISTRAL-7B DATASET v1.0 Category: Table Game ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_PLAYERS 4
#define MAX_RESOURCES 50
#define MIN_DICE_ROLL 1
#define MAX_DICE_ROLL 6

typedef struct Player {
    int playerID;
    int resources;
} Player;

void initializePlayers(Player players[NUM_PLAYERS]) {
    for (int i = 0; i < NUM_PLAYERS; i++) {
        players[i].playerID = i + 1;
        players[i].resources = 0;
    }
}

void rollDice(int *dice) {
    srand(time(NULL));
    for (int i = 0; i < 3; i++) {
        dice[i] = rand() % (MAX_DICE_ROLL + 1) + MIN_DICE_ROLL;
    }
}

void addResources(Player *player, int dice[]) {
    int total = 0;

    for (int i = 0; i < 3; i++) {
        total += dice[i];
    }

    player->resources += total;

    if (player->resources > MAX_RESOURCES) {
        player->resources = MAX_RESOURCES;
    }
}

void printPlayerResources(Player player) {
    printf("Player %d has %d resources.\n", player.playerID, player.resources);
}

int main() {
    Player players[NUM_PLAYERS];
    int dice[3];

    initializePlayers(players);

    for (int round = 1; round <= 10; round++) {
        printf("\n--- ROUND %d ---\n", round);

        for (int i = 0; i < NUM_PLAYERS; i++) {
            printf("Player %d's turn...\n", players[i].playerID);
            rollDice(dice);
            addResources(&players[i], dice);
            printPlayerResources(players[i]);
        }
    }

    printf("\n--- GAME OVER ---\n");

    return 0;
}