//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define DECK_SIZE 52
#define HAND_SIZE 5
#define SUITS 4
#define RANKS 13
#define PLAYERS 2

const char *suitNames[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
const char *rankNames[] = {
    "2", "3", "4", "5", "6", "7", 
    "8", "9", "10", "J", "Q", "K", "A"
};

typedef struct {
    int rank;
    int suit;
} Card;

typedef struct {
    Card hand[HAND_SIZE];
} Player;

Card deck[DECK_SIZE];
Player players[PLAYERS];

void initializeDeck() {
    int i = 0;
    for (int suit = 0; suit < SUITS; suit++) {
        for (int rank = 0; rank < RANKS; rank++) {
            deck[i].suit = suit;
            deck[i].rank = rank;
            i++;
        }
    }
}

void shuffleDeck() {
    for (int i = 0; i < DECK_SIZE; i++) {
        int r = rand() % DECK_SIZE;
        Card temp = deck[i];
        deck[i] = deck[r];
        deck[r] = temp;
    }
}

void dealCards() {
    for (int p = 0; p < PLAYERS; p++) {
        for (int cardIndex = 0; cardIndex < HAND_SIZE; cardIndex++) {
            players[p].hand[cardIndex] = deck[p * HAND_SIZE + cardIndex];
        }
    }
}

void printHand(Player player, int playerNumber) {
    printf("Player %d's Hand:\n", playerNumber + 1);
    for (int i = 0; i < HAND_SIZE; i++) {
        printf("   [%s of %s]\n", 
            rankNames[player.hand[i].rank], 
            suitNames[player.hand[i].suit]);
    }
    printf("\n");
}

void compareHands() {
    printf("Comparing Hands!\n");
    // Basic comparison based on the highest card
    int winner = 0;
    int highestCardRank = -1;

    for (int p = 0; p < PLAYERS; p++) {
        int currentHighest = -1;
        for (int c = 0; c < HAND_SIZE; c++) {
            if (players[p].hand[c].rank > currentHighest) {
                currentHighest = players[p].hand[c].rank;
            }
        }
        printf("Player %d's highest card: %s\n", p + 1, 
            rankNames[currentHighest]);

        if (currentHighest > highestCardRank) {
            highestCardRank = currentHighest;
            winner = p;
        }
    }
    printf("Player %d wins with highest card!\n", winner + 1);
}

int main() {
    srand(time(NULL));
    initializeDeck();
    shuffleDeck();
    dealCards();

    for (int i = 0; i < PLAYERS; i++) {
        printHand(players[i], i);
    }

    compareHands();

    printf("Thanks for playing!\n");
    return 0;
}