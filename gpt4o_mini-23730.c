//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DECK_SIZE 52
#define HAND_SIZE 2
#define NUM_PLAYERS 2

// Card structure to hold value and suit
typedef struct {
    int value; // Card value (2-14, with 11-14 being J, Q, K, A)
    char suit; // Card suit (C, D, H, S)
} Card;

// Function prototypes
void initializeDeck(Card deck[]);
void shuffleDeck(Card deck[]);
void dealCards(Card deck[], Card hands[NUM_PLAYERS][HAND_SIZE]);
void printHand(Card hand[HAND_SIZE], int player);
int calculateHandValue(Card hand[HAND_SIZE]);
void printWinner(int winner);

int main() {
    printf("Welcome to the Energetic Poker Game!\n\n");

    Card deck[DECK_SIZE];
    Card hands[NUM_PLAYERS][HAND_SIZE];

    initializeDeck(deck);
    shuffleDeck(deck);
    dealCards(deck, hands);

    for (int i = 0; i < NUM_PLAYERS; i++) {
        printf("Player %d's hand:\n", i + 1);
        printHand(hands[i], i + 1);
    }

    int winner = (calculateHandValue(hands[0]) > calculateHandValue(hands[1])) ? 0 : 1;
    printWinner(winner);

    return 0;
}

// Function to initialize the deck with values and suits
void initializeDeck(Card deck[]) {
    char suits[] = {'C', 'D', 'H', 'S'};
    for (int i = 0; i < DECK_SIZE; i++) {
        deck[i].value = (i % 13) + 2; // Values from 2 to 14
        deck[i].suit = suits[i / 13];  // Assign suits
    }
}

// Function to shuffle the deck
void shuffleDeck(Card deck[]) {
    srand(time(0));
    for (int i = DECK_SIZE - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

// Function to deal cards to players
void dealCards(Card deck[], Card hands[NUM_PLAYERS][HAND_SIZE]) {
    for (int i = 0; i < NUM_PLAYERS; i++) {
        for (int j = 0; j < HAND_SIZE; j++) {
            hands[i][j] = deck[i * HAND_SIZE + j]; // Deal two cards to each player
        }
    }
}

// Function to print a player's hand
void printHand(Card hand[HAND_SIZE], int player) {
    for (int i = 0; i < HAND_SIZE; i++) {
        printf("Card %d: %d of %c\n", i + 1, hand[i].value, hand[i].suit);
    }
    printf("\n");
}

// Function to calculate the hand value
int calculateHandValue(Card hand[HAND_SIZE]) {
    return hand[0].value + hand[1].value; // Simple sum of the card values
}

// Function to print the winner
void printWinner(int winner) {
    printf("The winner is Player %d! Congratulations!\n", winner + 1);
}