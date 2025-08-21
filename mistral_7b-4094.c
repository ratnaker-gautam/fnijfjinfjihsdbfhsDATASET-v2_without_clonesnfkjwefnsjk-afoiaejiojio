//MISTRAL-7B DATASET v1.0 Category: Poker Game ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <time.h>

typedef enum Suit { HEARTS, DIAMONDS, CLUBS, SPADES } Suit;
typedef enum Rank { TWO, THREE, FOUR, FIVE, SIX, SEVEN, EIGHT, NINE, TEN, JACK, QUEEN, KING, ACE } Rank;

typedef struct Card {
    Rank rank;
    Suit suit;
} Card;

void printCard(Card card) {
    const char *ranks[] = { "TWO", "THREE", "FOUR", "FIVE", "SIX", "SEVEN", "EIGHT", "NINE", "TEN",
                             "JACK", "QUEEN", "KING", "ACE" };
    const char *suits[] = { "HEARTS", "DIAMONDS", "CLUBS", "SPADES" };

    printf("%s of %s\n", ranks[(int)card.rank], suits[(int)card.suit]);
}

void dealCard(Card *hand, int *numCards, Card *deck, int *numDeckCards) {
    if (*numCards >= 5) {
        printf("Hand is full.\n");
        return;
    }

    if (*numDeckCards <= 0) {
        printf("Deck is empty.\n");
        return;
    }

    hand[*numCards] = deck[*numDeckCards - 1];
    (*numCards)++;
    (*numDeckCards)--;

    printf("Dealt card to hand.\n");
    printCard(hand[*numCards - 1]);
}

void shuffleDeck(Card *deck, int numDeckCards) {
    int i, j;
    Card temp;

    for (i = numDeckCards - 1; i > 0; i--) {
        j = rand() % (i + 1);
        temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void initDeck(Card *deck) {
    for (int i = 0; i < 52; i++) {
        deck[i].rank = (Rank)i % 13;
        deck[i].suit = (Suit)(i / 13);
    }
}

void printHand(Card *hand, int numCards) {
    for (int i = 0; i < numCards; i++) {
        printCard(hand[i]);
    }
}

void printScores(Card *hand, int numCards) {
    int count[13] = { 0 };

    for (int i = 0; i < numCards; i++) {
        count[(int)hand[i].rank]++;
    }

    int score = 0;

    for (int i = 0; i < 13; i++) {
        if (count[i] > 0) {
            score += i * count[i];
        }
    }

    printf("Score: %d\n", score);
}

int main() {
    srand(time(NULL));

    Card hand[5];
    Card deck[52];
    int numCards = 0;
    int numDeckCards = 52;

    initDeck(deck);
    shuffleDeck(deck, numDeckCards);

    for (int i = 0; i < 5; i++) {
        dealCard(hand, &numCards, deck, &numDeckCards);
    }

    printHand(hand, numCards);
    printScores(hand, numCards);

    return 0;
}