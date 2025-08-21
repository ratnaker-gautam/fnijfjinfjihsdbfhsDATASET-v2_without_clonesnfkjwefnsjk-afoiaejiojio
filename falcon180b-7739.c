//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLAYERS 5
#define MAX_CARDS 25
#define MAX_NUMBERS 75
#define WILD_CARD "*"

typedef struct {
    char name[20];
    int cards[MAX_CARDS];
} Player;

void initPlayer(Player *player) {
    for (int i = 0; i < MAX_CARDS; i++) {
        player->cards[i] = 0;
    }
}

void printCard(int card) {
    if (card == WILD_CARD) {
        printf("Wild Card\n");
    } else {
        printf("%d\n", card);
    }
}

void printPlayer(Player player) {
    printf("Player: %s\n", player.name);
    printf("Cards:");
    for (int i = 0; i < MAX_CARDS; i++) {
        printCard(player.cards[i]);
    }
}

int main() {
    srand(time(NULL));
    Player players[MAX_PLAYERS];
    for (int i = 0; i < MAX_PLAYERS; i++) {
        initPlayer(&players[i]);
    }
    int numPlayers = rand() % MAX_PLAYERS + 1;
    for (int i = 0; i < numPlayers; i++) {
        printf("Enter player name: ");
        scanf("%s", players[i].name);
    }
    int numCards = rand() % MAX_CARDS + 1;
    for (int i = 0; i < numCards; i++) {
        int card = rand() % MAX_NUMBERS + 1;
        if (card % 15 == 0 || card % 15 == 7) {
            card = WILD_CARD;
        }
        for (int j = 0; j < numPlayers; j++) {
            players[j].cards[i] = card;
        }
    }
    for (int i = 0; i < numPlayers; i++) {
        printPlayer(players[i]);
    }
    return 0;
}