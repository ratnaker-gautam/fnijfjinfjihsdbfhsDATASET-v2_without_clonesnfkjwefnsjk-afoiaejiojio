//Falcon-180B DATASET v1.0 Category: Poker Game ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DECK_SIZE 52
#define NUM_PLAYERS 2
#define NUM_CARDS_DEALT 5

enum CardSuit { HEARTS, DIAMONDS, CLUBS, SPADES };
enum CardRank { TWO, THREE, FOUR, FIVE, SIX, SEVEN, EIGHT, NINE, TEN, JACK, QUEEN, KING, ACE };

struct Card {
    enum CardSuit suit;
    enum CardRank rank;
};

void shuffleDeck(struct Card deck[DECK_SIZE]) {
    for (int i = 0; i < DECK_SIZE; i++) {
        int j = rand() % DECK_SIZE;
        struct Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void dealCard(struct Card deck[DECK_SIZE], struct Card hand[NUM_PLAYERS][NUM_CARDS_DEALT]) {
    for (int i = 0; i < NUM_PLAYERS; i++) {
        for (int j = 0; j < NUM_CARDS_DEALT; j++) {
            int index = (i * NUM_CARDS_DEALT) + j;
            hand[i][j] = deck[index];
        }
    }
}

int evaluateHand(struct Card hand[NUM_CARDS_DEALT]) {
    int score = 0;
    int numAces = 0;

    for (int i = 0; i < NUM_CARDS_DEALT; i++) {
        if (hand[i].rank == ACE) {
            numAces++;
        } else if (hand[i].rank >= TWO && hand[i].rank <= KING) {
            score += hand[i].rank - TWO + 1;
        }
    }

    while (numAces > 0 && score <= 21) {
        score += 10;
        numAces--;
    }

    return score;
}

int main() {
    struct Card deck[DECK_SIZE];
    for (int i = 0; i < DECK_SIZE; i++) {
        deck[i].suit = (enum CardSuit)(i / 13);
        deck[i].rank = (enum CardRank)(i % 13);
    }

    srand(time(NULL));
    shuffleDeck(deck);

    struct Card playerHands[NUM_PLAYERS][NUM_CARDS_DEALT];
    dealCard(deck, playerHands);

    int playerScores[NUM_PLAYERS] = {0};
    for (int i = 0; i < NUM_PLAYERS; i++) {
        playerScores[i] = evaluateHand(playerHands[i]);
    }

    int dealerScore = 0;
    dealCard(deck, playerHands[NUM_PLAYERS - 1]);
    dealerScore = evaluateHand(playerHands[NUM_PLAYERS - 1]);

    printf("Player 1 score: %d\n", playerScores[0]);
    printf("Player 2 score: %d\n", playerScores[1]);
    printf("Dealer score: %d\n", dealerScore);

    return 0;
}