//Falcon-180B DATASET v1.0 Category: Poker Game ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARDS 52
#define NUM_PLAYERS 2

enum CardSuit { HEARTS, DIAMONDS, CLUBS, SPADES };
enum CardRank { TWO, THREE, FOUR, FIVE, SIX, SEVEN, EIGHT, NINE, TEN, JACK, QUEEN, KING, ACE };

struct Card {
    enum CardSuit suit;
    enum CardRank rank;
};

struct Hand {
    struct Card cards[7];
    int num_cards;
};

void shuffleDeck(struct Card deck[NUM_CARDS]) {
    srand(time(0));

    for (int i = 0; i < NUM_CARDS; i++) {
        deck[i].suit = (enum CardSuit) rand() % 4;
        deck[i].rank = (enum CardRank) rand() % 13;
    }
}

void dealCard(struct Card deck[NUM_CARDS], struct Hand *hand) {
    hand->cards[hand->num_cards] = deck[deck[0].rank];
    deck[0] = deck[deck[0].rank + 1];
    hand->num_cards++;
}

int compareHands(struct Hand hand1, struct Hand hand2) {
    for (int i = 0; i < hand1.num_cards; i++) {
        if (hand1.cards[i].rank > hand2.cards[i].rank) {
            return 1;
        } else if (hand1.cards[i].rank < hand2.cards[i].rank) {
            return -1;
        }
    }

    return 0;
}

int main() {
    struct Card deck[NUM_CARDS];
    shuffleDeck(deck);

    struct Hand playerHands[NUM_PLAYERS];
    struct Hand dealerHand;

    for (int i = 0; i < NUM_PLAYERS; i++) {
        for (int j = 0; j < 7; j++) {
            dealCard(deck, &playerHands[i]);
        }
    }

    for (int i = 0; i < 7; i++) {
        dealCard(deck, &dealerHand);
    }

    int playerWins[NUM_PLAYERS] = {0};
    int dealerWins[NUM_PLAYERS] = {0};

    for (int i = 0; i < NUM_PLAYERS; i++) {
        if (compareHands(playerHands[i], dealerHand) == 1) {
            playerWins[i]++;
        } else if (compareHands(playerHands[i], dealerHand) == -1) {
            dealerWins[i]++;
        }
    }

    printf("Player 1 wins: %d\n", playerWins[0]);
    printf("Player 2 wins: %d\n", playerWins[1]);
    printf("Dealer wins: %d\n", dealerWins[0]);
    printf("Dealer wins: %d\n", dealerWins[1]);

    return 0;
}