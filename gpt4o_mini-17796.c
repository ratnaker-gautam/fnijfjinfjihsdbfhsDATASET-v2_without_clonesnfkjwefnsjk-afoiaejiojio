//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARDS 52
#define NUM_PLAYERS 2
#define CARDS_IN_HAND 5

typedef struct {
    char *rank;
    char *suit;
} Card;

Card deck[NUM_CARDS];

void initializeDeck() {
    char *ranks[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};
    char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
    int index = 0;

    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 13; j++) {
            deck[index].rank = ranks[j];
            deck[index].suit = suits[i];
            index++;
        }
    }
}

void shuffleDeck() {
    for (int i = 0; i < NUM_CARDS; i++) {
        int j = rand() % NUM_CARDS;
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void dealCards(Card hand[][CARDS_IN_HAND]) {
    for (int i = 0; i < NUM_PLAYERS; i++) {
        for (int j = 0; j < CARDS_IN_HAND; j++) {
            hand[i][j] = deck[i * CARDS_IN_HAND + j];
        }
    }
}

void printHand(Card hand[]) {
    for (int i = 0; i < CARDS_IN_HAND; i++) {
        printf("%s of %s\n", hand[i].rank, hand[i].suit);
    }
}

int main(void) {
    Card playerHands[NUM_PLAYERS][CARDS_IN_HAND];
    srand(time(NULL));

    initializeDeck();
    shuffleDeck();
    dealCards(playerHands);

    printf("Player 1's hand:\n");
    printHand(playerHands[0]);
    printf("\nPlayer 2's hand:\n");
    printHand(playerHands[1]);

    printf("\nThanks for playing!\n");
    return 0;
}