//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DECK_SIZE 52
#define HAND_SIZE 5

// Enum for suits
typedef enum {
    CLUBS, DIAMONDS, HEARTS, SPADES
} Suit;

// Structure for cards
typedef struct {
    int value; // 1-13 for Ace to King
    Suit suit;
} Card;

// Function prototypes
void initializeDeck(Card *deck);
void shuffleDeck(Card *deck);
void dealHands(Card *deck, Card *playerHand, Card *dealerHand);
void sortHand(Card *hand);
void printHand(Card *hand, const char *name);
int evaluateHand(Card *hand);
void displayResults(int playerValue, int dealerValue);

int main() {
    Card deck[DECK_SIZE];
    Card playerHand[HAND_SIZE];
    Card dealerHand[HAND_SIZE];

    srand(time(NULL)); // Seed for random number generator
    initializeDeck(deck);
    shuffleDeck(deck);
    dealHands(deck, playerHand, dealerHand);
    
    sortHand(playerHand);
    sortHand(dealerHand);

    printHand(playerHand, "Player");
    printHand(dealerHand, "Dealer");

    int playerValue = evaluateHand(playerHand);
    int dealerValue = evaluateHand(dealerHand);

    displayResults(playerValue, dealerValue);
    
    return 0;
}

void initializeDeck(Card *deck) {
    for (int i = 0; i < DECK_SIZE; i++) {
        deck[i].value = (i % 13) + 1;
        deck[i].suit = i / 13;
    }
}

void shuffleDeck(Card *deck) {
    for (int i = 0; i < DECK_SIZE; i++) {
        int j = rand() % DECK_SIZE;
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void dealHands(Card *deck, Card *playerHand, Card *dealerHand) {
    for (int i = 0; i < HAND_SIZE; i++) {
        playerHand[i] = deck[i];
        dealerHand[i] = deck[i + HAND_SIZE];
    }
}

void sortHand(Card *hand) {
    for (int i = 0; i < HAND_SIZE - 1; i++) {
        for (int j = 0; j < HAND_SIZE - i - 1; j++) {
            if (hand[j].value > hand[j + 1].value) {
                Card temp = hand[j];
                hand[j] = hand[j + 1];
                hand[j + 1] = temp;
            }
        }
    }
}

void printHand(Card *hand, const char *name) {
    printf("%s's Hand: ", name);
    for (int i = 0; i < HAND_SIZE; i++) {
        const char *suitNames[] = {"Clubs", "Diamonds", "Hearts", "Spades"};
        printf("%d of %s%s ", hand[i].value, suitNames[hand[i].suit], (i < HAND_SIZE - 1) ? ", " : "\n");
    }
}

int evaluateHand(Card *hand) {
    int valueCount[14] = {0}; // Count occurrences of each value
    for (int i = 0; i < HAND_SIZE; i++) {
        valueCount[hand[i].value]++;
    }

    for (int i = 1; i < 14; i++) {
        if (valueCount[i] == 5) {
            return 100; // Five of a kind (in this case impossible)
        }
        if (valueCount[i] == 4) {
            return 80; // Four of a kind
        }
        if (valueCount[i] == 3) {
            return 50; // Three of a kind
        }
        if (valueCount[i] == 2) {
            return 20; // One pair
        }
    }
    return 0; // No special hand
}

void displayResults(int playerValue, int dealerValue) {
    printf("Player Hand Value: %d\n", playerValue);
    printf("Dealer Hand Value: %d\n", dealerValue);
    
    if (playerValue > dealerValue) {
        printf("Player wins!\n");
    } else if (playerValue < dealerValue) {
        printf("Dealer wins!\n");
    } else {
        printf("It's a tie!\n");
    }
}