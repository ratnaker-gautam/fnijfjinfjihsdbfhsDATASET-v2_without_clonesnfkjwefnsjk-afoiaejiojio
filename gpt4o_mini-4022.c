//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_CARDS 52
#define HAND_SIZE 5

// Enumeration for card suits
typedef enum {
    HEARTS,
    DIAMONDS,
    CLUBS,
    SPADES
} Suit;

// Card structure
typedef struct {
    int value;
    Suit suit;
} Card;

// Function to initialize a standard deck of cards
void initializeDeck(Card deck[]) {
    int index = 0;
    for (int suit = HEARTS; suit <= SPADES; suit++) {
        for (int value = 1; value <= 13; value++) {
            deck[index].value = value;
            deck[index].suit = (Suit)suit;
            index++;
        }
    }
}

// Function to shuffle the deck
void shuffleDeck(Card deck[]) {
    srand(time(NULL));
    for (int i = 0; i < MAX_CARDS; i++) {
        int randomIndex = rand() % MAX_CARDS;
        Card temp = deck[i];
        deck[i] = deck[randomIndex];
        deck[randomIndex] = temp;
    }
}

// Function to print a card
void printCard(Card card) {
    const char *values[] = {"", "Ace", "2", "3", "4", "5", "6", "7", "8", "9", "10", "Jack", "Queen", "King"};
    const char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
    printf("%s of %s", values[card.value], suits[card.suit]);
}

// Function to deal hands
void dealHands(Card deck[], Card hands[][HAND_SIZE], int numPlayers) {
    for (int i = 0; i < HAND_SIZE; i++) {
        for (int player = 0; player < numPlayers; player++) {
            hands[player][i] = deck[i * numPlayers + player];
        }
    }
}

// Function to print hands for all players
void printHands(Card hands[][HAND_SIZE], int numPlayers) {
    for (int player = 0; player < numPlayers; player++) {
        printf("Player %d's hand:\n", player + 1);
        for (int i = 0; i < HAND_SIZE; i++) {
            printCard(hands[player][i]);
            printf(i < HAND_SIZE - 1 ? ", " : "\n");
        }
        printf("\n");
    }
}

// Main function for the Happy Card Game
int main() {
    printf("🎉 Welcome to the Happy Card Game! 🎉\n\n");

    // Initialize deck and hands
    Card deck[MAX_CARDS];
    Card hands[4][HAND_SIZE]; // Support for up to 4 players

    initializeDeck(deck);
    shuffleDeck(deck);

    int numPlayers;
    do {
        printf("How many players (2 to 4)? ");
        scanf("%d", &numPlayers);
    } while (numPlayers < 2 || numPlayers > 4);

    // Deal hands to players
    dealHands(deck, hands, numPlayers);

    // Print out the hands
    printHands(hands, numPlayers);

    printf("Thank you for playing! 🎊\n");
    return 0;
}