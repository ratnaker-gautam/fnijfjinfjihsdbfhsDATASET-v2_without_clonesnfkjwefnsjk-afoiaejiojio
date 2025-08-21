//Falcon-180B DATASET v1.0 Category: Poker Game ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARDS 52

enum CardSuit {
    HEARTS,
    DIAMONDS,
    CLUBS,
    SPADES
};

enum CardRank {
    ACE = 1,
    TWO,
    THREE,
    FOUR,
    FIVE,
    SIX,
    SEVEN,
    EIGHT,
    NINE,
    TEN,
    JACK,
    QUEEN,
    KING
};

struct Card {
    enum CardSuit suit;
    enum CardRank rank;
};

void shuffleDeck(struct Card deck[NUM_CARDS]) {
    srand(time(NULL));
    for (int i = 0; i < NUM_CARDS; i++) {
        deck[i].suit = (enum CardSuit) rand() % 4;
        deck[i].rank = (enum CardRank) rand() % 13;
    }
}

void printCard(struct Card card) {
    switch (card.suit) {
        case HEARTS:
            printf("Hearts");
            break;
        case DIAMONDS:
            printf("Diamonds");
            break;
        case CLUBS:
            printf("Clubs");
            break;
        case SPADES:
            printf("Spades");
            break;
    }
    printf(" %d", card.rank);
}

int main() {
    struct Card deck[NUM_CARDS];
    shuffleDeck(deck);

    printf("Dealing cards...\n");
    for (int i = 0; i < NUM_CARDS; i++) {
        printf("Card %d: ", i + 1);
        printCard(deck[i]);
        printf("\n");
    }

    return 0;
}