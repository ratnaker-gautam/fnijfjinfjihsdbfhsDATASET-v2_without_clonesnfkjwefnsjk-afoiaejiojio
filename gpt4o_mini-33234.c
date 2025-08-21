//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARDS 52
#define CARDS_PER_PLAYER 2

// Card structure
typedef struct {
    int value; // 1-13 (1 = Ace, 11 = Jack, 12 = Queen, 13 = King)
    char suit; // 'H', 'D', 'C', 'S' for Hearts, Diamonds, Clubs, Spades
} Card;

// Function prototypes
void initializeDeck(Card deck[]);
void shuffleDeck(Card deck[]);
void dealCards(Card deck[], Card hand1[], Card hand2[]);
void printHand(Card hand[], int numCards);
int evaluateHand(Card hand[], int numCards);
const char* cardValueToString(int value);

int main() {
    Card deck[NUM_CARDS];
    Card player1Hand[CARDS_PER_PLAYER];
    Card player2Hand[CARDS_PER_PLAYER];

    srand(time(NULL)); // Seed for randomness

    // Initialize and shuffle the deck
    initializeDeck(deck);
    shuffleDeck(deck);

    // Deal cards to both players
    dealCards(deck, player1Hand, player2Hand);

    // Print hands
    printf("Player 1's hand:\n");
    printHand(player1Hand, CARDS_PER_PLAYER);
    printf("Player 2's hand:\n");
    printHand(player2Hand, CARDS_PER_PLAYER);

    // Evaluate hands
    int score1 = evaluateHand(player1Hand, CARDS_PER_PLAYER);
    int score2 = evaluateHand(player2Hand, CARDS_PER_PLAYER);

    // Determine winner
    printf("\nPlayer 1's score: %d\n", score1);
    printf("Player 2's score: %d\n", score2);

    if (score1 > score2) {
        printf("Player 1 wins!\n");
    } else if (score2 > score1) {
        printf("Player 2 wins!\n");
    } else {
        printf("It's a tie!\n");
    }

    return 0;
}

void initializeDeck(Card deck[]) {
    char suits[] = {'H', 'D', 'C', 'S'};
    int index = 0;

    for (int i = 0; i < 4; i++) { // 4 suits
        for (int j = 1; j <= 13; j++) { // 1-13 values
            deck[index].value = j;
            deck[index].suit = suits[i];
            index++;
        }
    }
}

void shuffleDeck(Card deck[]) {
    for (int i = 0; i < NUM_CARDS; i++) {
        int r = rand() % NUM_CARDS; // Random index
        // Swap
        Card temp = deck[i];
        deck[i] = deck[r];
        deck[r] = temp;
    }
}

void dealCards(Card deck[], Card hand1[], Card hand2[]) {
    for (int i = 0; i < CARDS_PER_PLAYER; i++) {
        hand1[i] = deck[i];           // Player 1 gets the first 2 cards
        hand2[i] = deck[i + 2];       // Player 2 gets the next 2 cards
    }
}

void printHand(Card hand[], int numCards) {
    for (int i = 0; i < numCards; i++) {
        printf("%s of %c\n", cardValueToString(hand[i].value), hand[i].suit);
    }
}

int evaluateHand(Card hand[], int numCards) {
    int maxValue = 0;
    for (int i = 0; i < numCards; i++) {
        if (hand[i].value > maxValue) {
            maxValue = hand[i].value;
        }
    }
    return maxValue;
}

const char* cardValueToString(int value) {
    switch (value) {
        case 1: return "Ace";
        case 11: return "Jack";
        case 12: return "Queen";
        case 13: return "King";
        default: return (char[3]){value + '0', '\0'}; // Return number as string
    }
}