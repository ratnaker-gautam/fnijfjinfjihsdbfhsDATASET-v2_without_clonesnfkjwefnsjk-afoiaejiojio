//MISTRAL-7B DATASET v1.0 Category: Poker Game ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define NUM_CARDS 52
#define NUM_PLAYERS 5
#define MAX_NAME_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    int chips;
} Player;

typedef struct {
    int rank;
    int suit;
} Card;

void initializeDeck(Card deck[NUM_CARDS]);
void shuffleDeck(Card deck[NUM_CARDS]);
void dealHand(Card hands[NUM_PLAYERS][NUM_CARDS], Card deck[NUM_CARDS]);
void printHand(const char* name, const Card hand[NUM_CARDS]);
void calculateWinner(const Player players[NUM_PLAYERS], const Card hands[NUM_PLAYERS][NUM_CARDS]);

int main() {
    srand(time(NULL));

    Player players[NUM_PLAYERS];

    for (int i = 0; i < NUM_PLAYERS; i++) {
        printf("Player %d, please enter your name: ", i + 1);
        fgets(players[i].name, MAX_NAME_LENGTH, stdin);
        players[i].chips = 1000;
    }

    Card deck[NUM_CARDS];
    initializeDeck(deck);
    shuffleDeck(deck);

    Card hands[NUM_PLAYERS][NUM_CARDS];
    dealHand(hands, deck);

    printf("\n");

    for (int i = 0; i < NUM_PLAYERS; i++) {
        printf("Player %s:\n", players[i].name);
        printHand(players[i].name, hands[i]);
    }

    calculateWinner(players, hands);

    return 0;
}

void initializeDeck(Card deck[NUM_CARDS]) {
    for (int i = 0; i < NUM_CARDS; i++) {
        deck[i].rank = i % 13 + 1;
        deck[i].suit = i / 13;
    }
}

void shuffleDeck(Card deck[NUM_CARDS]) {
    for (int i = NUM_CARDS - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void dealHand(Card hands[NUM_PLAYERS][NUM_CARDS], Card deck[NUM_CARDS]) {
    for (int player = 0; player < NUM_PLAYERS; player++) {
        for (int card = 0; card < NUM_CARDS; card++) {
            hands[player][card] = deck[card];
        }
    }
}

void printHand(const char* name, const Card hand[NUM_CARDS]) {
    printf("%s:\n", name);
    for (int card = 0; card < NUM_CARDS; card++) {
        printf("Card %d: Rank %d, Suit %d\n", card + 1, hand[card].rank, hand[card].suit);
    }
}

void calculateWinner(const Player players[NUM_PLAYERS], const Card hands[NUM_PLAYERS][NUM_CARDS]) {
    int winners[NUM_PLAYERS] = {-1};
    int maxChips = 0;

    for (int i = 0; i < NUM_PLAYERS; i++) {
        int rankSum = 0;

        for (int card = 0; card < NUM_CARDS; card++) {
            rankSum += hands[i][card].rank;
        }

        if (rankSum > maxChips) {
            maxChips = rankSum;
            winners[0] = i;
        }
    }

    printf("\nThe winner is Player %s with a total rank of %d chips.\n", players[winners[0]].name, maxChips);
}