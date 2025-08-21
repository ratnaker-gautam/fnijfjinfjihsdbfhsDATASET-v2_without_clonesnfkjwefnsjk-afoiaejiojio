//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_CARDS 52
#define NUM_PLAYERS 4
#define NUM_CARDS_PER_PLAYER 5

// Card structure
typedef struct {
    char suit[9]; // Hearts, Diamonds, Clubs, Spades
    char rank[3]; // 2-10, J, Q, K, A
} Card;

// Deck of cards
Card deck[NUM_CARDS];

// Function to initialize the deck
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

// Function to shuffle the deck
void shuffleDeck() {
    for (int i = 0; i < NUM_CARDS; i++) {
        int randIndex = rand() % NUM_CARDS;
        Card temp = deck[i];
        deck[i] = deck[randIndex];
        deck[randIndex] = temp;
    }
}

// Function to deal cards to players
void dealCards(Card players[NUM_PLAYERS][NUM_CARDS_PER_PLAYER]) {
    int cardIndex = 0;
    for (int i = 0; i < NUM_PLAYERS; i++) {
        for (int j = 0; j < NUM_CARDS_PER_PLAYER; j++) {
            players[i][j] = deck[cardIndex++];
        }
    }
}

// Function to display player's cards
void displayPlayerCards(Card playerCards[NUM_CARDS_PER_PLAYER], int playerNumber) {
    printf("Player %d's cards:\n", playerNumber + 1);
    for (int i = 0; i < NUM_CARDS_PER_PLAYER; i++) {
        printf("%s of %s\n", playerCards[i].rank, playerCards[i].suit);
    }
    printf("\n");
}

// Function to determine the winning player based on the highest card rank
int determineWinner(Card players[NUM_PLAYERS][NUM_CARDS_PER_PLAYER]) {
    int winner = -1;
    int maxRankValue = -1;
    const char *rankOrder[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};

    for (int i = 0; i < NUM_PLAYERS; i++) {
        for (int j = 0; j < NUM_CARDS_PER_PLAYER; j++) {
            int currentRankValue = -1;
            for (int k = 0; k < 13; k++) {
                if (strcmp(players[i][j].rank, rankOrder[k]) == 0) {
                    currentRankValue = k;
                    break;
                }
            }
            if (currentRankValue > maxRankValue) {
                maxRankValue = currentRankValue;
                winner = i;
            }
        }
    }
    return winner;
}

int main() {
    srand(time(NULL));

    // Initialize game
    initializeDeck();
    shuffleDeck();

    Card players[NUM_PLAYERS][NUM_CARDS_PER_PLAYER];

    // Deal cards
    dealCards(players);

    // Display cards for each player
    for (int i = 0; i < NUM_PLAYERS; i++) {
        displayPlayerCards(players[i], i);
    }

    // Determine the winner
    int winner = determineWinner(players);
    printf("The winner is Player %d!\n", winner + 1);

    return 0;
}