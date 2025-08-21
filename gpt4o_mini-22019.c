//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_CARDS 52
#define HAND_SIZE 5
#define NUM_RANKS 13
#define NUM_SUITS 4

typedef struct {
    int rank;
    int suit;
} Card;

const char *rankNames[NUM_RANKS] = {
    "2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"
};

const char *suitNames[NUM_SUITS] = {
    "Hearts", "Diamonds", "Clubs", "Spades"
};

void shuffleDeck(Card deck[]) {
    for (int i = 0; i < NUM_CARDS; i++) {
        int j = rand() % NUM_CARDS;
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void initializeDeck(Card deck[]) {
    for (int i = 0; i < NUM_CARDS; i++) {
        deck[i].rank = i % NUM_RANKS;
        deck[i].suit = i / NUM_RANKS;
    }
}

void dealHands(Card deck[], Card playerHand[], Card dealerHand[]) {
    for (int i = 0; i < HAND_SIZE; i++) {
        playerHand[i] = deck[i];
        dealerHand[i] = deck[i + HAND_SIZE];
    }
}

void printHand(Card hand[]) {
    for (int i = 0; i < HAND_SIZE; i++) {
        printf("%s of %s\n", rankNames[hand[i].rank], suitNames[hand[i].suit]);
    }
}

int compareHands(Card playerHand[], Card dealerHand[]) {
    int playerScore = 0;
    int dealerScore = 0;
    for (int i = 0; i < HAND_SIZE; i++) {
        playerScore += playerHand[i].rank;
        dealerScore += dealerHand[i].rank;
    }
    return playerScore - dealerScore;
}

int main() {
    srand(time(NULL)); // Initialize random seed
    Card deck[NUM_CARDS];
    Card playerHand[HAND_SIZE];
    Card dealerHand[HAND_SIZE];

    initializeDeck(deck);
    shuffleDeck(deck);
    dealHands(deck, playerHand, dealerHand);

    printf("Welcome to the Happy Poker Game!\n");
    printf("Here are your cards:\n");
    printHand(playerHand);

    printf("\nAnd the dealer's cards:\n");
    printHand(dealerHand);

    int result = compareHands(playerHand, dealerHand);
    if (result > 0) {
        printf("\nCongratulations! You win!\n");
    } else if (result < 0) {
        printf("\nOh no! The dealer wins! Better luck next time.\n");
    } else {
        printf("\nIt's a tie! What a close game!\n");
    }

    printf("\nThanks for playing! Hope you had a lot of fun! 🎉\n");
    return 0;
}