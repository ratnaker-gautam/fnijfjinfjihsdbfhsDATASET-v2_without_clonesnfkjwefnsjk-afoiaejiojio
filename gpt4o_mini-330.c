//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_CARDS 52
#define NUM_PLAYERS 2
#define CARDS_PER_PLAYER 5

// Define card structure
typedef struct Card {
    char *suit;
    char *value;
} Card;

// Define deck of cards
Card deck[NUM_CARDS];

// Function to initialize the deck
void initializeDeck() {
    const char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
    const char *values[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};
    
    int index = 0;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 13; j++) {
            deck[index].suit = suits[i];
            deck[index].value = values[j];
            index++;
        }
    }
}

// Function to shuffle the deck
void shuffleDeck() {
    srand(time(NULL));
    for (int i = 0; i < NUM_CARDS; i++) {
        int r = rand() % NUM_CARDS;
        Card temp = deck[i];
        deck[i] = deck[r];
        deck[r] = temp;
    }
}

// Function to print card
void printCard(Card card) {
    printf("%s of %s\n", card.value, card.suit);
}

// Function to deal cards to players
void dealCards(Card playerCards[NUM_PLAYERS][CARDS_PER_PLAYER]) {
    for (int i = 0; i < NUM_PLAYERS; i++) {
        for (int j = 0; j < CARDS_PER_PLAYER; j++) {
            playerCards[i][j] = deck[i * CARDS_PER_PLAYER + j];
        }
    }
}

// Function to display cards for each player
void displayPlayerCards(Card playerCards[NUM_PLAYERS][CARDS_PER_PLAYER]) {
    for (int i = 0; i < NUM_PLAYERS; i++) {
        printf("Player %d's Cards:\n", i + 1);
        for (int j = 0; j < CARDS_PER_PLAYER; j++) {
            printCard(playerCards[i][j]);
        }
        printf("\n");
    }
}

// Function to check for a win condition (for demonstration purposes)
int checkWinCondition(Card playerCards[NUM_PLAYERS][CARDS_PER_PLAYER]) {
    // Stupidly simplistic: player 1 wins if their first card is an Ace
    if (strcmp(playerCards[0][0].value, "A") == 0) {
        return 1; // Player 1 wins
    }
    return 0; // No winner yet
}

int main() {
    printf("Welcome to the Poker Game!\n");
    
    // Initialize deck and shuffle
    initializeDeck();
    shuffleDeck();

    // Allocate space for player cards
    Card playerCards[NUM_PLAYERS][CARDS_PER_PLAYER];

    // Deal cards
    dealCards(playerCards);

    // Show cards to players
    displayPlayerCards(playerCards);

    // Check for a winner (surprise!)
    int winner = checkWinCondition(playerCards);
    if (winner) {
        printf("Surprise! Player 1 wins with an Ace!\n");
    } else {
        printf("Oops! No winner this time, try again!\n");
    }

    return 0;
}