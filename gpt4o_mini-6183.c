//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARDS 52
#define NUM_PLAYERS 2
#define CARDS_PER_PLAYER 5

typedef struct {
    int number;
    int suit;
} Card;

typedef struct {
    Card hand[CARDS_PER_PLAYER];
    int bet;
} Player;

void initializeDeck(Card *deck);
void shuffleDeck(Card *deck);
void dealCards(Card *deck, Player *players);
void printHand(Player player);
int evaluateHand(Player player);
void determineWinner(Player *players);
void settleBets(Player *players);

int main() {
    Card deck[NUM_CARDS];
    Player players[NUM_PLAYERS];
    int i;

    srand(time(NULL));
    initializeDeck(deck);
    shuffleDeck(deck);
    dealCards(deck, players);

    for (i = 0; i < NUM_PLAYERS; i++) {
        printf("Player %d hand: ", i + 1);
        printHand(players[i]);
        players[i].bet = rand() % 100;  // Random bet between 0 and 99
        printf(" Player bet: %d\n", players[i].bet);
    }

    determineWinner(players);
    settleBets(players);

    return 0;
}

// Function to initialize the deck of cards
void initializeDeck(Card *deck) {
    int index = 0;
    for (int suit = 0; suit < 4; suit++) {
        for (int number = 1; number <= 13; number++) {
            deck[index].number = number;
            deck[index].suit = suit;
            index++;
        }
    }
}

// Function to shuffle the deck
void shuffleDeck(Card *deck) {
    for (int i = 0; i < NUM_CARDS; i++) {
        int r = rand() % NUM_CARDS;
        Card temp = deck[i];
        deck[i] = deck[r];
        deck[r] = temp;
    }
}

// Function to deal cards to players
void dealCards(Card *deck, Player *players) {
    for (int i = 0; i < NUM_PLAYERS; i++) {
        for (int j = 0; j < CARDS_PER_PLAYER; j++) {
            players[i].hand[j] = deck[i * CARDS_PER_PLAYER + j];
        }
    }
}

// Function to print player's hand
void printHand(Player player) {
    for (int i = 0; i < CARDS_PER_PLAYER; i++) {
        printf("%d of Suit %d | ", player.hand[i].number, player.hand[i].suit);
    }
}

// Simple hand evaluation logic based on the highest card
int evaluateHand(Player player) {
    int highest = 0;
    for (int i = 0; i < CARDS_PER_PLAYER; i++) {
        if (player.hand[i].number > highest) {
            highest = player.hand[i].number;
        }
    }
    return highest; // Return the highest card value
}

// Function to determine the winner based on hand evaluation
void determineWinner(Player *players) {
    int highestScore = 0;
    int winnerIndex = -1;

    for (int i = 0; i < NUM_PLAYERS; i++) {
        int score = evaluateHand(players[i]);
        printf("Player %d score: %d\n", i + 1, score);
        if (score > highestScore) {
            highestScore = score;
            winnerIndex = i;
        }
    }

    if (winnerIndex != -1) {
        printf("Winner is Player %d with a hand score of %d\n", winnerIndex + 1, highestScore);
    }
}

// Settles bets in this simple example (just prints them)
void settleBets(Player *players) {
    int totalPot = 0;

    for (int i = 0; i < NUM_PLAYERS; i++) {
        totalPot += players[i].bet;
    }

    printf("Total pot: %d\n", totalPot);
    for (int i = 0; i < NUM_PLAYERS; i++) {
        printf("Player %d's bet: %d\n", i + 1, players[i].bet);
    }
}