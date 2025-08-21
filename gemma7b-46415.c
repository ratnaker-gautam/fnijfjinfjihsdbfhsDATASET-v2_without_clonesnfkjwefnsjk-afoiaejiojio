//Gemma-7B DATASET v1.0 Category: Poker Game ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARDS 52

// Define a card structure
typedef struct Card {
    int number;
    char suit;
} Card;

// Create a deck of cards
Card deck[NUM_CARDS];

// Shuffle the deck
void shuffle(int num_cards) {
    for (int i = 0; i < num_cards; i++) {
        int r = rand() % num_cards;
        Card temp = deck[i];
        deck[i] = deck[r];
        deck[r] = temp;
    }
}

// Deal two cards to each player
void deal(int num_players) {
    for (int i = 0; i < num_players; i++) {
        for (int j = 0; j < 2; j++) {
            printf("Player %d: ", i + 1);
            printf("%d %c ", deck[0].number, deck[0].suit);
            printf("%d %c ", deck[1].number, deck[1].suit);
            printf("\n");
        }
    }
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create a deck of cards
    for (int i = 0; i < NUM_CARDS; i++) {
        deck[i].number = i + 1;
        deck[i].suit = 'c' + i % 4;
    }

    // Shuffle the deck
    shuffle(NUM_CARDS);

    // Deal two cards to each player
    deal(2);

    return 0;
}