//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_CARDS 52
#define HAND_SIZE 5
#define NUM_PLAYERS 2

typedef struct {
    char suit;
    char rank;
} Card;

typedef struct {
    Card hand[HAND_SIZE];
    int numCards;
} Player;

const char RANKS[] = {'2', '3', '4', '5', '6', '7', '8', '9', 'T', 'J', 'Q', 'K', 'A'};
const char SUITS[] = {'H', 'D', 'C', 'S'};

Card deck[NUM_CARDS];

void shuffleDeck() {
    for (int i = 0; i < NUM_CARDS; i++) {
        deck[i].rank = RANKS[i % 13];
        deck[i].suit = SUITS[i / 13];
    }
    for (int i = 0; i < NUM_CARDS; i++) {
        int r = rand() % NUM_CARDS;
        Card temp = deck[i];
        deck[i] = deck[r];
        deck[r] = temp;
    }
}

void dealCards(Player* players) {
    for (int i = 0; i < NUM_PLAYERS; i++) {
        for (int j = 0; j < HAND_SIZE; j++) {
            players[i].hand[j] = deck[i * HAND_SIZE + j];
        }
        players[i].numCards = HAND_SIZE;
    }
}

void printHand(Player player) {
    for (int i = 0; i < player.numCards; i++) {
        printf("%c%c ", player.hand[i].rank, player.hand[i].suit);
    }
    printf("\n");
}

void drawCards(Player* player) {
    char replace[HAND_SIZE + 1];
    printf("Current hand: ");
    printHand(*player);
    printf("Enter positions of cards to replace (1-5, or 0 to keep): ");
    scanf("%s", replace);

    for (int i = 0; i < HAND_SIZE; i++) {
        if (replace[i] == '1' + i) {
            player->hand[i] = deck[NUM_PLAYERS * HAND_SIZE + rand() % (NUM_CARDS - (NUM_PLAYERS * HAND_SIZE))];
        }
    }
}

void evaluateHand(Player player) {
    // Simplified evaluation (high card only)
    int ranks[15] = {0}; // Holds counts of each rank
    for (int i = 0; i < player.numCards; i++) {
        ranks[player.hand[i].rank - '2']++;
    }
    
    int hasPair = 0;
    for (int i = 0; i < 15; i++) {
        if (ranks[i] >= 2) {
            hasPair = 1;
            break;
        }
    }
    
    if (hasPair) {
        printf("You have a pair!\n");
    } else {
        printf("High card: %c\n", player.hand[0].rank); // Assuming it's sorted.
    }
}

int main() {
    srand((unsigned int)time(NULL));
    Player players[NUM_PLAYERS];

    shuffleDeck();
    dealCards(players);

    for (int i = 0; i < NUM_PLAYERS; i++) {
        printf("Player %d's turn:\n", i + 1);
        drawCards(&players[i]);
        evaluateHand(players[i]);
    }

    return 0;
}