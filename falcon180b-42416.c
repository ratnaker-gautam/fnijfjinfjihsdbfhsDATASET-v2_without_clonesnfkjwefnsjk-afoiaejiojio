//Falcon-180B DATASET v1.0 Category: Poker Game ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DECK_SIZE 52
#define NUM_PLAYERS 2
#define NUM_CARDS_PER_HAND 5

typedef struct {
    char *name;
    int hand[NUM_CARDS_PER_HAND];
} Player;

void shuffleDeck(int deck[DECK_SIZE]) {
    srand(time(NULL));
    for (int i = 0; i < DECK_SIZE; i++) {
        int j = rand() % DECK_SIZE;
        int temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void dealCard(int deck[DECK_SIZE], int *cardIndex, int hand[NUM_CARDS_PER_HAND]) {
    hand[*cardIndex] = deck[*cardIndex];
    (*cardIndex)++;
}

int evaluateHand(int hand[NUM_CARDS_PER_HAND]) {
    int value = 0;
    for (int i = 0; i < NUM_CARDS_PER_HAND; i++) {
        if (hand[i] == 0) {
            value += 2;
        } else if (hand[i] == 1 || hand[i] == 11 || hand[i] == 12) {
            value += 10;
        } else {
            value += hand[i];
        }
    }
    return value;
}

int main() {
    int deck[DECK_SIZE] = {0};
    shuffleDeck(deck);

    Player players[NUM_PLAYERS] = {{"Player 1"}, {"Player 2"}};
    int playerIndex = 0;

    while (playerIndex < NUM_PLAYERS) {
        printf("Dealing cards to player %s...\n", players[playerIndex].name);
        for (int i = 0; i < NUM_CARDS_PER_HAND; i++) {
            dealCard(deck, &i, players[playerIndex].hand);
        }
        playerIndex++;
    }

    int highestValue = 0;
    int winningPlayer = 0;

    for (int i = 0; i < NUM_PLAYERS; i++) {
        int value = evaluateHand(players[i].hand);
        if (value > highestValue) {
            highestValue = value;
            winningPlayer = i;
        }
    }

    printf("Player %s wins with a hand value of %d!\n", players[winningPlayer].name, highestValue);

    return 0;
}