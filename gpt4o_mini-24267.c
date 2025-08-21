//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARDS 52
#define HAND_SIZE 5

const char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
const char *ranks[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "Jack", "Queen", "King", "Ace"};

typedef struct {
    int rank;
    int suit;
} Card;

void printCard(Card card) {
    printf("%s of %s\n", ranks[card.rank], suits[card.suit]);
}

void shuffleDeck(Card deck[]) {
    for (int i = 0; i < NUM_CARDS; i++) {
        deck[i].rank = i % 13;
        deck[i].suit = i / 13;
    }
    for (int i = 0; i < NUM_CARDS; i++) {
        int j = rand() % NUM_CARDS;
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void dealHand(Card deck[], Card hand[]) {
    for (int i = 0; i < HAND_SIZE; i++) {
        hand[i] = deck[i];
    }
}

int findHighestCard(Card hand[]) {
    int highestIndex = 0;
    for (int i = 1; i < HAND_SIZE; i++) {
        if (hand[i].rank > hand[highestIndex].rank) {
            highestIndex = i;
        }
    }
    return highestIndex;
}

void displayHand(Card hand[]) {
    printf("Your Hand:\n");
    for (int i = 0; i < HAND_SIZE; i++) {
        printCard(hand[i]);
    }
}

int main() {
    srand(time(NULL)); // Seed random number generator

    Card deck[NUM_CARDS];
    Card hand[HAND_SIZE];

    shuffleDeck(deck);
    dealHand(deck, hand);
    displayHand(hand);

    int highestCardIndex = findHighestCard(hand);
    printf("The highest card is: ");
    printCard(hand[highestCardIndex]);

    return 0;
}