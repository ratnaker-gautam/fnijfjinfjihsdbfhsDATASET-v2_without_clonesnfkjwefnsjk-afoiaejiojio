//Gemma-7B DATASET v1.0 Category: Poker Game ; Style: real-life
#include <stdio.h>
#include <stdlib.h>

#define NUM_CARDS 52

// Card structure
typedef struct Card {
    int number;
    char suit;
} Card;

// Function to shuffle the cards
void shuffle(Card *cards) {
    for (int i = 0; i < NUM_CARDS; i++) {
        int r = rand() % NUM_CARDS;
        Card tmp = cards[i];
        cards[i] = cards[r];
        cards[r] = tmp;
    }
}

// Function to deal the cards
void deal(Card *cards, int numPlayers) {
    for (int i = 0; i < numPlayers; i++) {
        for (int j = 0; j < 5; j++) {
            cards[i * 5 + j] = cards[j];
        }
    }
}

int main() {
    // Create the cards
    Card cards[NUM_CARDS];
    for (int i = 0; i < NUM_CARDS; i++) {
        cards[i].number = i + 1;
        cards[i].suit = 'c' + i % 4;
    }

    // Shuffle the cards
    shuffle(cards);

    // Deal the cards
    deal(cards, 2);

    // Print the cards
    for (int i = 0; i < 10; i++) {
        printf("%d %c\n", cards[i].number, cards[i].suit);
    }

    return 0;
}