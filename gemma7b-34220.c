//Gemma-7B DATASET v1.0 Category: Stock market tracker ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_Players 4

typedef struct Player {
    char name[20];
    int cash;
    int portfolio[20];
    int numStocks;
} Player;

Player players[MAX_Players];

void initializePlayers() {
    for (int i = 0; i < MAX_Players; i++) {
        players[i].name[0] = '\0';
        players[i].cash = 10000;
        players[i].numStocks = 0;
    }
}

void displayPlayerInfo(int playerIndex) {
    printf("Player: %s\n", players[playerIndex].name);
    printf("Cash: $%d\n", players[playerIndex].cash);
    printf("Number of Stocks: %d\n", players[playerIndex].numStocks);
    printf("Portfolio:\n");
    for (int i = 0; i < players[playerIndex].numStocks; i++) {
        printf("%s - %d shares\n", players[playerIndex].portfolio[i], players[playerIndex].portfolio[i + 1]);
    }
}

int main() {
    initializePlayers();

    // Add some sample stocks
    players[0].portfolio[0] = "Apple";
    players[0].portfolio[1] = "Microsoft";
    players[0].portfolio[2] = "Amazon";
    players[0].numStocks = 3;

    players[1].portfolio[0] = "Google";
    players[1].portfolio[1] = "Tesla";
    players[1].numStocks = 2;

    displayPlayerInfo(0);
    displayPlayerInfo(1);

    return 0;
}