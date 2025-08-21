//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_CARDS 52
#define NUM_PLAYERS 2
#define CARDS_PER_PLAYER 5

typedef struct {
    char *suit;
    char *rank;
} Card;

Card deck[NUM_CARDS];
int currentCardIndex = 0;

void initializeDeck() {
    char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
    char *ranks[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};
    
    for (int suitIdx = 0; suitIdx < 4; suitIdx++) {
        for (int rankIdx = 0; rankIdx < 13; rankIdx++) {
            deck[suitIdx * 13 + rankIdx].suit = suits[suitIdx];
            deck[suitIdx * 13 + rankIdx].rank = ranks[rankIdx];
        }
    }
}

void shuffleDeck() {
    srand(time(NULL));
    for (int i = 0; i < NUM_CARDS; i++) {
        int j = rand() % NUM_CARDS;
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
    currentCardIndex = 0;
}

Card dealCard() {
    if (currentCardIndex < NUM_CARDS) {
        return deck[currentCardIndex++];
    } else {
        fprintf(stderr, "No more cards to deal!\n");
        exit(EXIT_FAILURE);
    }
}

void displayHand(Card *hand, int handSize) {
    for (int i = 0; i < handSize; i++) {
        printf("%s of %s\n", hand[i].rank, hand[i].suit);
    }
}

int main() {
    Card playersHands[NUM_PLAYERS][CARDS_PER_PLAYER];

    initializeDeck();
    shuffleDeck();

    // Deal cards to each player
    for (int player = 0; player < NUM_PLAYERS; player++) {
        for (int cardIdx = 0; cardIdx < CARDS_PER_PLAYER; cardIdx++) {
            playersHands[player][cardIdx] = dealCard();
        }
    }

    // Display each player's hand
    for (int player = 0; player < NUM_PLAYERS; player++) {
        printf("Player %d's Hand:\n", player + 1);
        displayHand(playersHands[player], CARDS_PER_PLAYER);
        printf("\n");
    }

    return 0;
}