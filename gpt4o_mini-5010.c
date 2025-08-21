//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define DECK_SIZE 52
#define HAND_SIZE 5
#define NUM_PLAYERS 2
#define MAX_NAME_LENGTH 50

// Card structure
typedef struct {
    char rank;
    char suit;
} Card;

// Player structure
typedef struct {
    char name[MAX_NAME_LENGTH];
    Card hand[HAND_SIZE];
} Player;

// Function prototypes
void initializeDeck(Card deck[]);
void shuffleDeck(Card deck[]);
void dealCards(Card deck[], Player players[]);
void displayHand(Player player);
int getHandValue(Player player);
void determineWinner(Player players[]);

// Main function
int main() {
    Card deck[DECK_SIZE];
    Player players[NUM_PLAYERS];

    // Get player names
    for (int i = 0; i < NUM_PLAYERS; i++) {
        printf("Enter name for Player %d: ", i + 1);
        fgets(players[i].name, MAX_NAME_LENGTH, stdin);
        players[i].name[strcspn(players[i].name, "\n")] = 0; // Remove newline character
    }

    // Initialize and shuffle the deck
    initializeDeck(deck);
    shuffleDeck(deck);

    // Deal cards to players
    dealCards(deck, players);

    // Display each players hand
    for (int i = 0; i < NUM_PLAYERS; i++) {
        printf("\n%s's hand: ", players[i].name);
        displayHand(players[i]);
    }

    // Determine and print the winner
    determineWinner(players);

    return 0;
}

// Initialize the deck with cards
void initializeDeck(Card deck[]) {
    char suits[] = {'H', 'D', 'C', 'S'}; // Hearts, Diamonds, Clubs, Spades
    char ranks[] = {'2', '3', '4', '5', '6', '7', '8', '9', 'T', 'J', 'Q', 'K', 'A'}; // Ranks from 2 to Ace

    int index = 0;
    for (int s = 0; s < 4; s++) {
        for (int r = 0; r < 13; r++) {
            deck[index].rank = ranks[r];
            deck[index].suit = suits[s];
            index++;
        }
    }
}

// Shuffle the deck of cards
void shuffleDeck(Card deck[]) {
    srand(time(NULL));
    for (int i = 0; i < DECK_SIZE; i++) {
        int j = rand() % DECK_SIZE;
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

// Deal hands to players
void dealCards(Card deck[], Player players[]) {
    int cardIndex = 0;
    for (int i = 0; i < NUM_PLAYERS; i++) {
        for (int j = 0; j < HAND_SIZE; j++) {
            players[i].hand[j] = deck[cardIndex++];
        }
    }
}

// Display the hand of a player
void displayHand(Player player) {
    for (int i = 0; i < HAND_SIZE; i++) {
        printf("%c%c ", player.hand[i].rank, player.hand[i].suit);
    }
    printf("\n");
}

// Calculate the value of a hand (simplified version)
int getHandValue(Player player) {
    int value = 0;
    for (int i = 0; i < HAND_SIZE; i++) {
        if (player.hand[i].rank >= '2' && player.hand[i].rank <= '9') {
            value += player.hand[i].rank - '0'; // Numeric rank
        } else if (player.hand[i].rank == 'T' || player.hand[i].rank == 'J' || player.hand[i].rank == 'Q' || player.hand[i].rank == 'K') {
            value += 10; // Face cards worth 10
        } else if (player.hand[i].rank == 'A') {
            value += 11; // Ace worth 11
        }
    }
    return value;
}

// Determine the winner based on hand values
void determineWinner(Player players[]) {
    int highestValue = 0;
    int winnerIndex = -1;

    for (int i = 0; i < NUM_PLAYERS; i++) {
        int handValue = getHandValue(players[i]);
        printf("%s's hand value: %d\n", players[i].name, handValue);

        if (handValue > highestValue) {
            highestValue = handValue;
            winnerIndex = i;
        }
    }

    if (winnerIndex != -1) {
        printf("%s wins with a hand value of %d!\n", players[winnerIndex].name, highestValue);
    }
}