//Gemma-7B DATASET v1.0 Category: Automated Fortune Teller ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define a structure to store the cards
typedef struct Card {
    char suit;
    int number;
} Card;

// Create a deck of cards
Card deck[52] = {
    {'H', 2}, {'H', 3}, {'H', 4}, {'H', 5}, {'H', 6},
    {'H', 7}, {'H', 8}, {'H', 9}, {'H', 10}, {'H', 11},
    {'H', 12}, {'H', 13}, {'C', 2}, {'C', 3}, {'C', 4},
    {'C', 5}, {'C', 6}, {'C', 7}, {'C', 8}, {'C', 9},
    {'C', 10}, {'C', 11}, {'C', 12}, {'C', 13}, {'S', 2},
    {'S', 3}, {'S', 4}, {'S', 5}, {'S', 6}, {'S', 7},
    {'S', 8}, {'S', 9}, {'S', 10}, {'S', 11}, {'S', 12},
    {'S', 13}, {'D', 2}, {'D', 3}, {'D', 4}, {'D', 5},
    {'D', 6}, {'D', 7}, {'D', 8}, {'D', 9}, {'D', 10},
    {'D', 11}, {'D', 12}, {'D', 13}
};

// Shuffle the deck
void shuffle(Card *deck) {
    for (int i = 0; i < 52; i++) {
        int r = rand() % 52;
        Card temp = deck[i];
        deck[i] = deck[r];
        deck[r] = temp;
    }
}

// Deal the cards
void deal(Card *deck) {
    for (int i = 0; i < 3; i++) {
        printf("%c %d ", deck[i].suit, deck[i].number);
    }
    printf("\n");
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Shuffle the deck
    shuffle(deck);

    // Deal the cards
    deal(deck);

    return 0;
}