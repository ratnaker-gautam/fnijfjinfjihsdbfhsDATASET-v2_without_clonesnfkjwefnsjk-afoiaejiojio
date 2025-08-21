//Gemma-7B DATASET v1.0 Category: Table Game ; Style: authentic
#include <stdio.h>
#include <stdlib.h>

#define NUM_CARDS 52

// Define the card structure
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

// Deal a card
Card deal_card() {
    return deck[0];
}

// Play a round of Go Fish
void go_fish() {
    // Deal two cards to each player
    Card card1 = deal_card();
    Card card2 = deal_card();

    // Check if the cards are the same
    if (card1.number == card2.number) {
        printf("Go Fish! You got a pair of %d's.\n", card1.number);
    } else {
        printf("Go Fish! You did not get a pair.\n");
    }
}

int main() {
    // Initialize the deck
    for (int i = 0; i < NUM_CARDS; i++) {
        deck[i].number = i + 1;
        deck[i].suit = 'c' + i / 13;
    }

    // Shuffle the deck
    shuffle(NUM_CARDS);

    // Play a round of Go Fish
    go_fish();

    return 0;
}