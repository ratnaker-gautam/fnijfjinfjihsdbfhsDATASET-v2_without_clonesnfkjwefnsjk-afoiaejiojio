//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_CARDS 52
#define NUM_PLAYERS 2
#define COMMUNITY_CARDS 5

typedef struct {
    char rank;
    char suit;
} Card;

typedef struct {
    Card hand[2];
} Player;

Card deck[NUM_CARDS];
Player players[NUM_PLAYERS];
Card community[COMMUNITY_CARDS];

void initializeDeck() {
    char ranks[] = "23456789TJQKA";
    char suits[] = "CDHS";
    int index = 0;

    for (int s = 0; s < 4; s++) {
        for (int r = 0; r < 13; r++) {
            deck[index].rank = ranks[r];
            deck[index].suit = suits[s];
            index++;
        }
    }
}

void shuffleDeck() {
    for (int i = 0; i < NUM_CARDS; i++) {
        int j = rand() % NUM_CARDS;
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void dealCards() {
    for (int i = 0; i < NUM_PLAYERS; i++) {
        players[i].hand[0] = deck[i * 2];
        players[i].hand[1] = deck[i * 2 + 1];
    }
}

void dealCommunityCards() {
    for (int i = 0; i < COMMUNITY_CARDS; i++) {
        community[i] = deck[NUM_PLAYERS * 2 + i];
    }
}

void printCard(Card card) {
    printf("%c%c ", card.rank, card.suit);
}

void printPlayerHand(int playerIndex) {
    printf("Player %d's Hand: ", playerIndex + 1);
    printCard(players[playerIndex].hand[0]);
    printCard(players[playerIndex].hand[1]);
    printf("\n");
}

void printCommunityCards() {
    printf("Community Cards: ");
    for (int i = 0; i < COMMUNITY_CARDS; i++) {
        printCard(community[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    initializeDeck();
    shuffleDeck();
    dealCards();
    dealCommunityCards();

    // Game display
    for (int i = 0; i < NUM_PLAYERS; i++) {
        printPlayerHand(i);
    }
    
    printCommunityCards();

    // Placeholder for betting round and winner determination - to be implemented
    printf("Next step: Implement the betting rounds and determine the winner.\n");

    return 0;
}