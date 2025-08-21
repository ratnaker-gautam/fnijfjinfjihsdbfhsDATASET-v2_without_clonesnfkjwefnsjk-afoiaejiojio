//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_CARDS 52
#define NUM_PLAYERS 2
#define CARDS_IN_HAND 5

// Define card structure
typedef struct {
    char rank[3];  // Two characters for rank e.g. "10"
    char suit;     // One character for suit e.g. 'H' for hearts
} Card;

// Define player structure
typedef struct {
    char name[50];
    Card hand[CARDS_IN_HAND];
} Player;

// Global variables
Card deck[NUM_CARDS];
int deck_index = 0;

// Function declarations
void initializeDeck();
void shuffleDeck();
void dealHands(Player *players);
void printHand(Player player);
int evaluateHand(Player player);
void announceWinner(Player *players);

int main() {
    Player players[NUM_PLAYERS];

    // Initialize the deck
    initializeDeck();
    shuffleDeck();
    
    // Get player names
    for (int i = 0; i < NUM_PLAYERS; i++) {
        printf("Enter name for Player %d: ", i + 1);
        fgets(players[i].name, sizeof(players[i].name), stdin);
        players[i].name[strcspn(players[i].name, "\n")] = 0; // Remove newline
    }
    
    // Deal hands to players
    dealHands(players);
    
    // Display player hands
    for (int i = 0; i < NUM_PLAYERS; i++) {
        printf("%s's hand:\n", players[i].name);
        printHand(players[i]);
    }
    
    // Evaluate and announce winner
    announceWinner(players);

    return 0;
}

void initializeDeck() {
    const char *ranks[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};
    const char suits[] = {'H', 'D', 'C', 'S'};

    for (int i = 0; i < 13; i++) {
        for (int j = 0; j < 4; j++) {
            strcpy(deck[i * 4 + j].rank, ranks[i]);
            deck[i * 4 + j].suit = suits[j];
        }
    }
}

void shuffleDeck() {
    srand(time(NULL));
    for (int i = 0; i < NUM_CARDS; i++) {
        int randIndex = rand() % NUM_CARDS;
        Card temp = deck[i];
        deck[i] = deck[randIndex];
        deck[randIndex] = temp;
    }
    deck_index = 0; // Reset deck index
}

void dealHands(Player *players) {
    for (int i = 0; i < NUM_PLAYERS; i++) {
        for (int j = 0; j < CARDS_IN_HAND; j++) {
            players[i].hand[j] = deck[deck_index++];
        }
    }
}

void printHand(Player player) {
    for (int i = 0; i < CARDS_IN_HAND; i++) {
        printf("%s%c ", player.hand[i].rank, player.hand[i].suit);
    }
    printf("\n");
}

int evaluateHand(Player player) {
    int value = 0;
    for (int i = 0; i < CARDS_IN_HAND; i++) {
        if (strcmp(player.hand[i].rank, "A") == 0) {
            value += 14; // Ace high
        } else if (strcmp(player.hand[i].rank, "K") == 0) {
            value += 13;
        } else if (strcmp(player.hand[i].rank, "Q") == 0) {
            value += 12;
        } else if (strcmp(player.hand[i].rank, "J") == 0) {
            value += 11;
        } else {
            value += atoi(player.hand[i].rank);
        }
    }
    return value;
}

void announceWinner(Player *players) {
    int highestValue = 0;
    int winnerIndex = 0;

    for (int i = 0; i < NUM_PLAYERS; i++) {
        int handValue = evaluateHand(players[i]);
        printf("%s's hand value: %d\n", players[i].name, handValue);
        if (handValue > highestValue) {
            highestValue = handValue;
            winnerIndex = i;
        }
    }
    
    printf("The winner is %s with a hand value of %d!\n", players[winnerIndex].name, highestValue);
}