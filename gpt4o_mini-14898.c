//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_CARDS 52
#define NUM_PLAYERS 2
#define CARDS_PER_PLAYER 5

const char *SUITS[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
const char *RANKS[] = {
    "2", "3", "4", "5", "6", "7", "8", "9", "10",
    "Jack", "Queen", "King", "Ace"};

typedef struct {
    int rank;
    int suit;
} Card;

typedef struct {
    Card hand[CARDS_PER_PLAYER];
    int score;
} Player;

Card deck[NUM_CARDS];
Player players[NUM_PLAYERS];

void shuffleDeck() {
    for (int i = 0; i < NUM_CARDS; i++) {
        deck[i].rank = i % 13; // Ranks 0-12
        deck[i].suit = i / 13; // Suits 0-3
    }
    
    for (int i = 0; i < NUM_CARDS; i++) {
        int j = rand() % NUM_CARDS;
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void dealCards() {
    for (int i = 0; i < NUM_PLAYERS; i++) {
        for (int j = 0; j < CARDS_PER_PLAYER; j++) {
            players[i].hand[j] = deck[i * CARDS_PER_PLAYER + j];
        }
    }
}

void printCard(Card card) {
    printf("%s of %s\n", RANKS[card.rank], SUITS[card.suit]);
}

void printPlayerHand(int playerIndex) {
    printf("Player %d's Hand:\n", playerIndex + 1);
    for (int j = 0; j < CARDS_PER_PLAYER; j++) {
        printCard(players[playerIndex].hand[j]);
    }
}

int calculateScore(Player *player) {
    int score = 0;
    for (int i = 0; i < CARDS_PER_PLAYER; i++) {
        score += player->hand[i].rank + 2; // Add 2 to convert 0-12 ranks to 2-14 values
    }
    player->score = score;
    return score;
}

void determineWinner() {
    int highestScore = 0;
    int winnerIndex = -1;
    
    for (int i = 0; i < NUM_PLAYERS; i++) {
        if (players[i].score > highestScore) {
            highestScore = players[i].score;
            winnerIndex = i;
        }
    }

    printf("Player %d wins with a score of %d!\n", winnerIndex + 1, highestScore);
}

int main() {
    srand(time(NULL)); // Seed for randomness
    shuffleDeck();
    dealCards();

    for (int i = 0; i < NUM_PLAYERS; i++) {
        printPlayerHand(i);
        calculateScore(&players[i]);
    }

    determineWinner();
    return 0;
}