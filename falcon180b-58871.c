//Falcon-180B DATASET v1.0 Category: Poker Game ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DECK_SIZE 52
#define NUM_PLAYERS 5
#define NUM_CARDS_PER_PLAYER 5

enum CardSuit { HEARTS, DIAMONDS, CLUBS, SPADES };
enum CardRank { TWO, THREE, FOUR, FIVE, SIX, SEVEN, EIGHT, NINE, TEN, JACK, QUEEN, KING, ACE };

struct Card {
    enum CardSuit suit;
    enum CardRank rank;
};

void shuffleDeck(struct Card* deck) {
    srand(time(NULL));
    for (int i = 0; i < DECK_SIZE; i++) {
        int suit = rand() % 4;
        int rank = rand() % 13;
        deck[i].suit = (enum CardSuit)suit;
        deck[i].rank = (enum CardRank)rank;
    }
}

void dealCard(struct Card* deck, struct Card* hand, int index) {
    hand[index] = deck[index];
    deck[index].suit = HEARTS;
    deck[index].rank = ACE;
}

int compareHands(struct Card* hand1, struct Card* hand2) {
    for (int i = 0; i < NUM_CARDS_PER_PLAYER; i++) {
        if (hand1[i].rank > hand2[i].rank) {
            return 1;
        } else if (hand1[i].rank < hand2[i].rank) {
            return -1;
        }
    }
    return 0;
}

int main() {
    struct Card deck[DECK_SIZE];
    shuffleDeck(deck);

    struct Card hands[NUM_PLAYERS][NUM_CARDS_PER_PLAYER];
    for (int i = 0; i < NUM_PLAYERS; i++) {
        for (int j = 0; j < NUM_CARDS_PER_PLAYER; j++) {
            dealCard(deck, hands[i], j);
        }
    }

    int winner = -1;
    for (int i = 0; i < NUM_PLAYERS; i++) {
        for (int j = i + 1; j < NUM_PLAYERS; j++) {
            int result = compareHands(hands[i], hands[j]);
            if (result == 1) {
                winner = i;
                break;
            } else if (result == -1) {
                winner = j;
                break;
            }
        }
    }

    printf("Winner: Player %d\n", winner + 1);

    return 0;
}