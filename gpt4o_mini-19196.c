//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARDS 52
#define CARDS_IN_HAND 5

// Define card suits and ranks
const char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
const char *ranks[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};

typedef struct {
    int rank;
    int suit;
} Card;

// Function prototypes
void shuffleDeck(Card *deck);
void dealCards(Card *deck, Card *hand, int start);
void printHand(Card *hand);
int compareHands(Card *playerHand, Card *computerHand);

int main() {
    srand(time(NULL)); // Seed random number generator

    Card deck[NUM_CARDS];
    for (int i = 0; i < NUM_CARDS; i++) {
        deck[i].rank = i % 13; // 0-12 (2-A)
        deck[i].suit = i / 13; // 0-3 (Hearts, Diamonds, Clubs, Spades)
    }

    shuffleDeck(deck);

    Card playerHand[CARDS_IN_HAND];
    Card computerHand[CARDS_IN_HAND];

    // Deal hands
    dealCards(deck, playerHand, 0);
    dealCards(deck, computerHand, CARDS_IN_HAND);

    // Display hands
    printf("Your hand:\n");
    printHand(playerHand);
    printf("\nComputer's hand:\n");
    printHand(computerHand);

    // Compare hands and determine winner
    int result = compareHands(playerHand, computerHand);
    if (result > 0)
        printf("\nYou win!\n");
    else if (result < 0)
        printf("\nComputer wins!\n");
    else
        printf("\nIt's a tie!\n");

    return 0;
}

// Function to shuffle the deck
void shuffleDeck(Card *deck) {
    for (int i = 0; i < NUM_CARDS; i++) {
        int r = rand() % NUM_CARDS;
        Card temp = deck[i];
        deck[i] = deck[r];
        deck[r] = temp;
    }
}

// Function to deal cards
void dealCards(Card *deck, Card *hand, int start) {
    for (int i = 0; i < CARDS_IN_HAND; i++) {
        hand[i] = deck[start + i];
    }
}

// Function to print a hand of cards
void printHand(Card *hand) {
    for (int i = 0; i < CARDS_IN_HAND; i++) {
        printf("%s of %s\n", ranks[hand[i].rank], suits[hand[i].suit]);
    }
}

// Function to compare hands (simplified to just compare highest card)
int compareHands(Card *playerHand, Card *computerHand) {
    int playerHigh = -1;
    int computerHigh = -1;

    // Find highest card in player hand
    for (int i = 0; i < CARDS_IN_HAND; i++) {
        if (playerHand[i].rank > playerHigh) {
            playerHigh = playerHand[i].rank;
        }
    }

    // Find highest card in computer hand
    for (int i = 0; i < CARDS_IN_HAND; i++) {
        if (computerHand[i].rank > computerHigh) {
            computerHigh = computerHand[i].rank;
        }
    }

    // Compare highest cards
    if (playerHigh > computerHigh) {
        return 1; // Player wins
    } else if (playerHigh < computerHigh) {
        return -1; // Computer wins
    } else {
        return 0; // Tie
    }
}