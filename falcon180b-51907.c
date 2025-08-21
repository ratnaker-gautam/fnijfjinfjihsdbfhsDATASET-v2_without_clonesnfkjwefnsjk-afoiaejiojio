//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARDS 8
#define NUM_ATTEMPTS 7

enum card_suit {
    HEARTS,
    DIAMONDS,
    CLUBS,
    SPADES
};

enum card_rank {
    ACE,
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

typedef struct card {
    enum card_suit suit;
    enum card_rank rank;
} Card;

void shuffle_deck(Card deck[NUM_CARDS]) {
    for (int i = 0; i < NUM_CARDS; i++) {
        int j = rand() % NUM_CARDS;
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

int main() {
    srand(time(NULL));

    Card deck[NUM_CARDS];
    for (int i = 0; i < NUM_CARDS; i++) {
        deck[i].suit = (enum card_suit)i;
        deck[i].rank = (enum card_rank)(i % 13 + 1);
    }

    shuffle_deck(deck);

    int num_matches = 0;

    for (int i = 0; i < NUM_ATTEMPTS; i++) {
        int card1_index = rand() % NUM_CARDS;
        int card2_index = rand() % NUM_CARDS;

        Card card1 = deck[card1_index];
        Card card2 = deck[card2_index];

        if (card1.suit == card2.suit || card1.rank == card2.rank) {
            num_matches++;
        }
    }

    printf("You found %d matches in %d attempts.\n", num_matches, NUM_ATTEMPTS);

    return 0;
}