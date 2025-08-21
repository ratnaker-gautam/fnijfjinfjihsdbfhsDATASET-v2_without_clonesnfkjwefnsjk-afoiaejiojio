//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARDS 5
#define NUM_PLAYERS 2
#define HAND_RANKS 10

const char *ranks[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};
const char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};

typedef struct {
    char rank[3];
    char suit[10];
} Card;

typedef struct {
    Card hand[NUM_CARDS];
} Player;

void shuffleDeck(Card *deck, int deckSize) {
    for (int i = 0; i < deckSize; i++) {
        int j = rand() % deckSize;
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void dealCards(Card *deck, Player *players, int numPlayers) {
    for (int i = 0; i < numPlayers; i++) {
        for (int j = 0; j < NUM_CARDS; j++) {
            players[i].hand[j] = deck[i * NUM_CARDS + j];
        }
    }
}

void printHand(Player player, int playerNum) {
    printf("Player %d's hand:\n", playerNum + 1);
    for (int i = 0; i < NUM_CARDS; i++) {
        printf("%s of %s\n", player.hand[i].rank, player.hand[i].suit);
    }
}

void setupDeck(Card *deck) {
    int index = 0;
    for (int i = 0; i < 13; i++) {
        for (int j = 0; j < 4; j++) {
            snprintf(deck[index].rank, sizeof(deck[index].rank), "%s", ranks[i]);
            snprintf(deck[index].suit, sizeof(deck[index].suit), "%s", suits[j]);
            index++;
        }
    }
}

void evaluateWinner(Player *players) {
    // Simplistic evaluation: Randomly choose a winner
    int winner = rand() % NUM_PLAYERS;
    printf("And the winner is Player %d! 🎉\n", winner + 1);
}

int main() {
    srand(time(NULL));  // Seed the random number generator

    printf("Welcome to the Ultimate Poker Game! 🃏\n");
    
    Card deck[52];
    setupDeck(deck);
    
    shuffleDeck(deck, 52);
    
    Player players[NUM_PLAYERS];
    
    dealCards(deck, players, NUM_PLAYERS);
    
    for (int i = 0; i < NUM_PLAYERS; i++) {
        printHand(players[i], i);
    }
    
    printf("Let's determine the winner...\n");
    evaluateWinner(players);
    
    printf("Thanks for playing! Until next time! 🌟\n");
    
    return 0;
}