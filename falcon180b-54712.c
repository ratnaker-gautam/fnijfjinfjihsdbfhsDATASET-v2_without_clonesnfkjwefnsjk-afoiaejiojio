//Falcon-180B DATASET v1.0 Category: Poker Game ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARDS 52
#define NUM_PLAYERS 4
#define NUM_ROUNDS 5

typedef struct {
    int rank;
    char suit;
} Card;

void shuffleDeck(Card deck[]) {
    int i, j;
    for (i = 0; i < NUM_CARDS; i++) {
        j = rand() % NUM_CARDS;
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void dealCard(Card deck[], int *topCard, Card hand[]) {
    if (*topCard >= NUM_CARDS) {
        shuffleDeck(deck);
        *topCard = 0;
    }
    hand[*topCard] = deck[*topCard];
    (*topCard)++;
}

int compareCards(Card hand1[], Card hand2[]) {
    int i;
    for (i = 0; i < NUM_CARDS; i++) {
        if (hand1[i].rank > hand2[i].rank) {
            return 1;
        } else if (hand1[i].rank < hand2[i].rank) {
            return -1;
        }
    }
    return 0;
}

void printHand(Card hand[]) {
    int i;
    for (i = 0; i < NUM_CARDS; i++) {
        printf("%c%c ", hand[i].suit, hand[i].rank + '2');
    }
    printf("\n");
}

int main() {
    Card deck[NUM_CARDS];
    int i, j;

    // Initialize deck
    for (i = 0; i < NUM_CARDS; i++) {
        deck[i].rank = i % 13 + 1;
        deck[i].suit = 'A' + (i / 13);
    }

    // Shuffle deck
    shuffleDeck(deck);

    // Deal hands
    Card hands[NUM_PLAYERS][NUM_CARDS];
    int topCard = 0;
    for (i = 0; i < NUM_PLAYERS; i++) {
        for (j = 0; j < NUM_CARDS; j++) {
            dealCard(deck, &topCard, hands[i]);
        }
    }

    // Evaluate hands
    int bestHand = 0;
    for (i = 1; i < NUM_PLAYERS; i++) {
        if (compareCards(hands[i], hands[bestHand]) > 0) {
            bestHand = i;
        }
    }

    // Print hands and winner
    printf("Player %d wins with:\n", bestHand + 1);
    printHand(hands[bestHand]);

    return 0;
}