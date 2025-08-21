//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_CARDS 52
#define HAND_SIZE 5
#define NUM_PLAYERS 2

const char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
const char *ranks[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};

typedef struct {
    char rank[3];
    char suit[10];
} Card;

typedef struct {
    Card hand[HAND_SIZE];
} Player;

void shuffleDeck(Card *deck) {
    for (int i = 0; i < NUM_CARDS; i++) {
        int r = rand() % NUM_CARDS;
        Card temp = deck[i];
        deck[i] = deck[r];
        deck[r] = temp;
    }
}

void initializeDeck(Card *deck) {
    int index = 0;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 13; j++) {
            strcpy(deck[index].rank, ranks[j]);
            strcpy(deck[index].suit, suits[i]);
            index++;
        }
    }
}

void dealHands(Card *deck, Player *players) {
    for (int i = 0; i < NUM_PLAYERS; i++) {
        for (int j = 0; j < HAND_SIZE; j++) {
            players[i].hand[j] = deck[i * HAND_SIZE + j];
        }
    }
}

void printHand(Player player) {
    printf("Player's Hand:\n");
    for (int i = 0; i < HAND_SIZE; i++) {
        printf("%s of %s\n", player.hand[i].rank, player.hand[i].suit);
    }
}

void evaluateHand(Player player) {
    printf("Evaluating Hand...\n");
    // Simple evaluation: just prints the highest card
    int highCardIndex = 0;
    for (int i = 1; i < HAND_SIZE; i++) {
        if (strcmp(player.hand[i].rank, player.hand[highCardIndex].rank) > 0) {
            highCardIndex = i;
        }
    }
    printf("Highest card: %s of %s\n", player.hand[highCardIndex].rank, player.hand[highCardIndex].suit);
}

int main() {
    srand(time(NULL));
    
    Card deck[NUM_CARDS];
    Player players[NUM_PLAYERS];

    initializeDeck(deck);
    shuffleDeck(deck);
    dealHands(deck, players);
    
    for (int i = 0; i < NUM_PLAYERS; i++) {
        printHand(players[i]);
        evaluateHand(players[i]);
        printf("\n");
    }

    return 0;
}