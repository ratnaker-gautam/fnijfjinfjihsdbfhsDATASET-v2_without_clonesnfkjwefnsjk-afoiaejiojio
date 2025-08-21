//Gemma-7B DATASET v1.0 Category: Table Game ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>

#define NUM_CARDS 52

typedef struct Card {
    int number;
    char suit;
} Card;

void shuffleCards(Card *cards) {
    for (int i = 0; i < NUM_CARDS; i++) {
        int r = rand() % NUM_CARDS;
        Card temp = cards[i];
        cards[i] = cards[r];
        cards[r] = temp;
    }
}

int dealCard(Card *cards) {
    for (int i = 0; i < NUM_CARDS; i++) {
        if (cards[i].number == 0) {
            return i;
        }
    }
    return -1;
}

int main() {
    Card cards[NUM_CARDS];
    for (int i = 0; i < NUM_CARDS; i++) {
        cards[i].number = i + 1;
        cards[i].suit = 'H';
    }

    shuffleCards(cards);

    int handSize = dealCard(cards);

    if (handSize == -1) {
        printf("No cards left.\n");
    } else {
        printf("Your hand has %d cards:\n", handSize);
        for (int i = 0; i < handSize; i++) {
            printf("%d of %c\n", cards[dealCard(cards)].number, cards[dealCard(cards)].suit);
        }
    }

    return 0;
}