//Falcon-180B DATASET v1.0 Category: Poker Game ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DECK_SIZE 52
#define NUM_PLAYERS 2
#define NUM_CARDS_PER_PLAYER 5

enum CardSuit { HEARTS, DIAMONDS, CLUBS, SPADES };
enum CardRank { TWO, THREE, FOUR, FIVE, SIX, SEVEN, EIGHT, NINE, TEN, JACK, QUEEN, KING, ACE };

struct Card {
    enum CardSuit suit;
    enum CardRank rank;
};

void shuffleDeck(struct Card deck[DECK_SIZE]) {
    srand(time(NULL));
    for (int i = 0; i < DECK_SIZE; i++) {
        struct Card temp = deck[i];
        int j = rand() % DECK_SIZE;
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void dealCard(struct Card deck[DECK_SIZE], struct Card hand[NUM_CARDS_PER_PLAYER]) {
    hand[0] = deck[0];
    for (int i = 1; i < NUM_CARDS_PER_PLAYER; i++) {
        hand[i] = deck[i * 2];
    }
}

int main() {
    struct Card deck[DECK_SIZE];
    for (int i = 0; i < DECK_SIZE; i++) {
        deck[i].suit = (i % 13) + 1; // 1-13 for suits, 0-12 for ranks
        deck[i].rank = (i / 13) + 1;
    }
    shuffleDeck(deck);

    struct Card player1Hand[NUM_CARDS_PER_PLAYER];
    struct Card player2Hand[NUM_CARDS_PER_PLAYER];
    dealCard(deck, player1Hand);
    dealCard(deck, player2Hand);

    int player1Score = 0;
    int player2Score = 0;

    for (int i = 0; i < NUM_CARDS_PER_PLAYER; i++) {
        player1Score += getCardValue(player1Hand[i]);
        player2Score += getCardValue(player2Hand[i]);
    }

    printf("Player 1 score: %d\n", player1Score);
    printf("Player 2 score: %d\n", player2Score);

    return 0;
}

int getCardValue(struct Card card) {
    if (card.rank >= TWO && card.rank <= NINE) {
        return card.rank + 2;
    } else if (card.rank >= TEN && card.rank <= KING) {
        return 10;
    } else {
        return 11;
    }
}