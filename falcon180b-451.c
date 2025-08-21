//Falcon-180B DATASET v1.0 Category: Poker Game ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DECK_SIZE 52
#define NUM_PLAYERS 2
#define NUM_CARDS_DEALT 5

typedef struct {
    char *name;
    int hand[NUM_CARDS_DEALT];
} Player;

void shuffleDeck(int deck[DECK_SIZE]) {
    int i, j, temp;
    srand(time(NULL));
    for (i = 0; i < DECK_SIZE; i++) {
        j = rand() % DECK_SIZE;
        temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

int dealCard(int deck[DECK_SIZE]) {
    int card = deck[0];
    deck[0] = deck[DECK_SIZE - 1];
    deck[DECK_SIZE - 1] = card;
    return card;
}

void displayHand(Player player) {
    int i;
    printf("Name: %s\n", player.name);
    for (i = 0; i < NUM_CARDS_DEALT; i++) {
        printf("%d ", player.hand[i]);
    }
    printf("\n");
}

int main() {
    int deck[DECK_SIZE];
    int i, j;

    // Initialize deck
    for (i = 0; i < DECK_SIZE; i++) {
        deck[i] = i + 1;
    }

    // Shuffle deck
    shuffleDeck(deck);

    // Deal cards to players
    Player players[NUM_PLAYERS];
    for (i = 0; i < NUM_PLAYERS; i++) {
        players[i].name = (char *)malloc(sizeof(char) * 20);
        sprintf(players[i].name, "Player %d", i + 1);
        for (j = 0; j < NUM_CARDS_DEALT; j++) {
            players[i].hand[j] = dealCard(deck);
        }
    }

    // Evaluate hands
    int winner = -1;
    for (i = 0; i < NUM_PLAYERS; i++) {
        int handValue = players[i].hand[0];
        if (handValue == 1) {
            handValue = 11;
        } else if (handValue == 0) {
            handValue = 10;
        }
        for (j = 1; j < NUM_CARDS_DEALT; j++) {
            handValue += players[i].hand[j];
        }
        if (handValue > 21) {
            players[i].hand[j - 1] = dealCard(deck);
            handValue -= players[i].hand[j - 1];
            handValue += players[i].hand[j - 1];
        }
        if (winner == -1 || handValue > winner) {
            winner = handValue;
        }
    }

    // Display hands
    for (i = 0; i < NUM_PLAYERS; i++) {
        displayHand(players[i]);
    }

    return 0;
}