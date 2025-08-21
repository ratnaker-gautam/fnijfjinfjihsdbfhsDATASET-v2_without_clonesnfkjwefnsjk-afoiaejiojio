//Falcon2-11B DATASET v1.0 Category: Poker Game ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef struct player {
    char name[100];
    int chips;
} Player;

typedef struct hand {
    int rank;
    int cards[5];
} Hand;

typedef struct deck {
    int cards[52];
} Deck;

void shuffle(Deck *deck) {
    int i, j;
    for (i = 0; i < 26; i++) {
        int k = rand() % (i + 1);
        int temp = deck->cards[i];
        deck->cards[i] = deck->cards[k];
        deck->cards[k] = temp;
    }
}

void deal(Player *players, int numPlayers, Deck *deck) {
    int i;
    for (i = 0; i < numPlayers; i++) {
        int card = deck->cards[0];
        deck->cards[0] = deck->cards[52];
        deck->cards[52] = card;
        strcpy(players[i].name, "Player ");
        strcat(players[i].name, (char *)&deck->cards[0]);
        players[i].chips = 100;
        printf("Player %s has %d chips.\n", players[i].name, players[i].chips);
        printf("Player %s is dealt: ", players[i].name);
        printf("%d ", deck->cards[0]);
        for (int j = 1; j < 5; j++) {
            printf("%d ", deck->cards[j]);
        }
        printf("\n");
    }
}

int main() {
    Deck deck;
    Player players[4];
    int numPlayers = 4;

    shuffle(&deck);
    deal(players, numPlayers, &deck);

    return 0;
}