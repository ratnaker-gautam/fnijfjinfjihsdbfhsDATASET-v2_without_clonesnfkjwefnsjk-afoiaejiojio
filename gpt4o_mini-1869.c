//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_CARDS 52
#define NUM_PLAYERS 2

// Card structure
typedef struct {
    char suit[10];
    char rank[3];
} Card;

// Deck of cards
Card deck[NUM_CARDS];

// Function Declarations
void initializeDeck();
void shuffleDeck();
void dealCards(Card playerCards[NUM_PLAYERS][2]);
int evaluateWinner(Card playerCards[NUM_PLAYERS][2]);
void displayCards(Card cards[NUM_PLAYERS][2], int playerCount);

int main() {
    srand(time(NULL)); // Seed for randomness
    
    initializeDeck(); // Initialize and shuffle the deck
    shuffleDeck();

    // Player's and dealer's cards
    Card playerCards[NUM_PLAYERS][2];
    
    // Deal the cards
    dealCards(playerCards);

    // Display the cards
    displayCards(playerCards, NUM_PLAYERS);

    // Evaluate the winner
    int winner = evaluateWinner(playerCards);
    printf("Player %d wins!\n", winner + 1);

    return 0;
}

void initializeDeck() {
    const char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
    const char *ranks[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};

    int index = 0;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 13; j++) {
            strcpy(deck[index].suit, suits[i]);
            strcpy(deck[index].rank, ranks[j]);
            index++;
        }
    }
}

void shuffleDeck() {
    for (int i = 0; i < NUM_CARDS; i++) {
        int r = rand() % NUM_CARDS;
        Card temp = deck[i];
        deck[i] = deck[r];
        deck[r] = temp;
    }
}

void dealCards(Card playerCards[NUM_PLAYERS][2]) {
    for (int i = 0; i < NUM_PLAYERS; i++) {
        playerCards[i][0] = deck[i * 2];     // Deal 2 cards to each player
        playerCards[i][1] = deck[i * 2 + 1];
    }
}

int evaluateWinner(Card playerCards[NUM_PLAYERS][2]) {
    // Basic evaluation logic: Simple high card evaluation
    int values[NUM_PLAYERS] = {0, 0}; // Player scores based on hand values
    
    // Calculate score for each player
    for (int i = 0; i < NUM_PLAYERS; i++) {
        for (int j = 0; j < 2; j++) {
            if (strcmp(playerCards[i][j].rank, "A") == 0) values[i] += 14;
            else if (strcmp(playerCards[i][j].rank, "K") == 0) values[i] += 13;
            else if (strcmp(playerCards[i][j].rank, "Q") == 0) values[i] += 12;
            else if (strcmp(playerCards[i][j].rank, "J") == 0) values[i] += 11;
            else values[i] += atoi(playerCards[i][j].rank); // Convert to integer values
        }
    }

    // Determine winner
    return values[0] > values[1] ? 0 : 1; // Return player index
}

void displayCards(Card cards[NUM_PLAYERS][2], int playerCount) {
    for (int i = 0; i < playerCount; i++) {
        printf("Player %d's Cards: ", i + 1);
        for (int j = 0; j < 2; j++) {
            printf("%s of %s  ", cards[i][j].rank, cards[i][j].suit);
        }
        printf("\n");
    }
}