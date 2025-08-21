//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of cards in the game
#define NUM_CARDS 10

// Define the card structure
typedef struct {
    int value;
    char *suit;
} Card;

// Function to initialize the deck of cards
void initDeck(Card deck[]) {
    int i;
    for (i = 0; i < NUM_CARDS; i++) {
        deck[i].value = i + 1;
        deck[i].suit = "Hearts";
    }
}

// Function to shuffle the deck of cards
void shuffleDeck(Card deck[]) {
    int i, j;
    for (i = 0; i < NUM_CARDS; i++) {
        j = rand() % NUM_CARDS;
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

// Function to print a card
void printCard(Card card) {
    printf("%d of %s\n", card.value, card.suit);
}

// Function to compare two cards
int compareCards(Card card1, Card card2) {
    if (card1.value == card2.value) {
        return 0;
    } else if (card1.value > card2.value) {
        return 1;
    } else {
        return -1;
    }
}

// Function to play the memory game
void playGame(Card deck[]) {
    int i, j, matches = 0;
    for (i = 0; i < NUM_CARDS; i++) {
        for (j = i + 1; j < NUM_CARDS; j++) {
            if (compareCards(deck[i], deck[j]) == 0) {
                matches++;
            }
        }
    }
    printf("You found %d matches!\n", matches);
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    Card deck[NUM_CARDS];
    initDeck(deck);
    shuffleDeck(deck);

    playGame(deck);

    return 0;
}