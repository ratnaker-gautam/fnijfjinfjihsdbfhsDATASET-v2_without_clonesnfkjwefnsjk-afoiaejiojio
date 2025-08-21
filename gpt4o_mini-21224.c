//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DECK_SIZE 52
#define HAND_SIZE 5

// Enum for suits and ranks
typedef enum { HEARTS, DIAMONDS, CLUBS, SPADES } Suit;
typedef enum { TWO = 2, THREE, FOUR, FIVE, SIX, SEVEN, EIGHT, NINE, TEN, JACK, QUEEN, KING, ACE } Rank;

// Struct to represent a playing card
typedef struct {
    Suit suit;
    Rank rank;
} Card;

// Function declarations
void shuffleDeck(Card deck[]);
void dealCards(Card deck[], Card hand[], int start);
void printCard(Card card);
void printHand(Card hand[]);
void playPoker();

int main() {
    printf("🎉 Welcome to the Energetic C Poker Game! ♠️♥️♦️♣️\n\n");
    playPoker();
    return 0;
}

// Shuffle the deck randomly
void shuffleDeck(Card deck[]) {
    for (int i = 0; i < DECK_SIZE; i++) {
        int j = rand() % DECK_SIZE;
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

// Deal cards to a player's hand
void dealCards(Card deck[], Card hand[], int start) {
    for (int i = 0; i < HAND_SIZE; i++) {
        hand[i] = deck[start + i];
    }
}

// Print a single card
void printCard(Card card) {
    const char *ranks[] = { "?", "2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A" };
    const char *suits[] = { "♥️", "♦️", "♣️", "♠️" };
    
    printf("%s%s ", ranks[card.rank], suits[card.suit]);
}

// Print a player's hand
void printHand(Card hand[]) {
    printf("Your hand: ");
    for (int i = 0; i < HAND_SIZE; i++) {
        printCard(hand[i]);
    }
    printf("\n");
}

// Main function to play Poker
void playPoker() {
    srand(time(NULL));  // Seed random number generator
    Card deck[DECK_SIZE];
    Card hand[HAND_SIZE];

    // Initialize the deck
    int k = 0;
    for (int s = HEARTS; s <= SPADES; s++) {
        for (int r = TWO; r <= ACE; r++) {
            deck[k].suit = s;
            deck[k].rank = r;
            k++;
        }
    }

    shuffleDeck(deck);  // Shuffle the deck
    dealCards(deck, hand, 0);  // Deal cards to the hand
    printHand(hand);  // Show the player's hand

    char playAgain;
    do {
        printf("\nDo you want to play again? (y/n): ");
        scanf(" %c", &playAgain);
        if (playAgain == 'y' || playAgain == 'Y') {
            shuffleDeck(deck);
            dealCards(deck, hand, 0);
            printHand(hand);
        }
    } while (playAgain == 'y' || playAgain == 'Y');

    printf("Thanks for playing! 🎊\n");
}