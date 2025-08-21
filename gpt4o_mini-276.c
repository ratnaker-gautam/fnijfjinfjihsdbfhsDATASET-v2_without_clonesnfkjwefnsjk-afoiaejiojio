//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARDS 52
#define NUM_PLAYERS 2
#define HAND_SIZE 5

typedef struct {
    char *suit;
    char *rank;
} Card;

Card deck[NUM_CARDS];
Card playerHands[NUM_PLAYERS][HAND_SIZE];

// Function declarations
void initializeDeck();
void shuffleDeck();
void dealCards();
void printHand(int player);

int main() {
    srand(time(NULL)); // Seed the random number generator
    initializeDeck();
    shuffleDeck();
    dealCards();

    // Print hands of all players
    for (int i = 0; i < NUM_PLAYERS; i++) {
        printf("Player %d's hand:\n", i + 1);
        printHand(i);
        printf("\n");
    }
    
    return 0;
}

// Initializes the deck of cards
void initializeDeck() {
    char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
    char *ranks[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "Jack", "Queen", "King", "Ace"};
    
    int index = 0;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 13; j++) {
            deck[index].suit = suits[i];
            deck[index].rank = ranks[j];
            index++;
        }
    }
}

// Shuffles the deck of cards
void shuffleDeck() {
    for (int i = 0; i < NUM_CARDS; i++) {
        int j = rand() % NUM_CARDS;
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

// Deals cards to players
void dealCards() {
    for (int player = 0; player < NUM_PLAYERS; player++) {
        for (int card = 0; card < HAND_SIZE; card++) {
            playerHands[player][card] = deck[player * HAND_SIZE + card];
        }
    }
}

// Prints the hand of a player
void printHand(int player) {
    for (int card = 0; card < HAND_SIZE; card++) {
        printf("%s of %s\n", playerHands[player][card].rank, playerHands[player][card].suit);
    }
}