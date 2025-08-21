//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define DECK_SIZE 52
#define HAND_SIZE 5

// Poker card structure
typedef struct {
    char *rank;
    char *suit;
} Card;

// Function prototypes
void createDeck(Card deck[]);
void shuffleDeck(Card deck[]);
void dealCards(Card deck[], Card hand[], int *deck_index);
void displayHand(Card hand[]);

int main() {
    Card deck[DECK_SIZE];
    Card playerHand[HAND_SIZE];
    int deckIndex = 0;

    // Generate the deck of cards
    createDeck(deck);

    // Shuffle the deck
    shuffleDeck(deck);

    // Deal the cards to the player
    dealCards(deck, playerHand, &deckIndex);

    // Display the player's hand
    printf("Your Poker Hand:\n");
    displayHand(playerHand);

    return 0;
}

// Create a deck of cards
void createDeck(Card deck[]) {
    char *ranks[] = { "2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A" };
    char *suits[] = { "Hearts", "Diamonds", "Clubs", "Spades" };

    int index = 0;
    for(int i = 0; i < 4; i++) {
        for(int j = 0; j < 13; j++) {
            deck[index].rank = ranks[j];
            deck[index].suit = suits[i];
            index++;
        }
    }
}

// Shuffle the deck randomly
void shuffleDeck(Card deck[]) {
    srand(time(NULL));
    for (int i = DECK_SIZE - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

// Deal a hand of cards
void dealCards(Card deck[], Card hand[], int *deck_index) {
    for (int i = 0; i < HAND_SIZE; i++) {
        hand[i] = deck[*deck_index];
        (*deck_index)++;
    }
}

// Display the player's hand
void displayHand(Card hand[]) {
    for(int i = 0; i < HAND_SIZE; i++) {
        printf("%s of %s\n", hand[i].rank, hand[i].suit);
    }
}