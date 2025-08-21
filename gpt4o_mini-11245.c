//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_CARDS 52
#define NUM_HANDS 2
#define CARDS_PER_HAND 5

typedef struct {
    char suit[10];
    char rank[3];
} Card;

void createDeck(Card deck[NUM_CARDS]) {
    const char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
    const char *ranks[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};
    
    int index = 0;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 13; j++) {
            strcpy(deck[index].suit, suits[i]);
            strcpy(deck[index].rank, ranks[j]);
            index++;
        }
    }
}

void shuffleDeck(Card deck[NUM_CARDS]) {
    for (int i = 0; i < NUM_CARDS; i++) {
        int r = rand() % NUM_CARDS;
        Card temp = deck[i];
        deck[i] = deck[r];
        deck[r] = temp;
    }
}

void dealHands(Card deck[NUM_CARDS], Card hands[NUM_HANDS][CARDS_PER_HAND]) {
    for (int i = 0; i < NUM_HANDS; i++) {
        for (int j = 0; j < CARDS_PER_HAND; j++) {
            hands[i][j] = deck[i * CARDS_PER_HAND + j];
        }
    }
}

void printCard(Card card) {
    printf("%s of %s\n", card.rank, card.suit);
}

void printHand(Card hand[CARDS_PER_HAND]) {
    for (int i = 0; i < CARDS_PER_HAND; i++) {
        printCard(hand[i]);
    }
    printf("\n");
}

int main() {
    Card deck[NUM_CARDS];
    Card hands[NUM_HANDS][CARDS_PER_HAND];
    
    // Seed random number generator
    srand(time(NULL));

    // Create and shuffle deck
    createDeck(deck);
    shuffleDeck(deck);

    // Deal hands
    dealHands(deck, hands);

    // Display the hands
    printf("Player 1's hand:\n");
    printHand(hands[0]);

    printf("Player 2's hand:\n");
    printHand(hands[1]);

    // Simplistic winner declaration
    // In a real game, you'd evaluate the hands
    printf("Winner is Player %d (this is where you would evaluate hands)!\n", (rand() % NUM_HANDS) + 1);

    return 0;
}