//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 3
#define WIDTH 3
#define TOTAL_CARDS 6
#define NUM_CARDS_PER_ROW (WIDTH * HEIGHT / 2)

enum CardSuit { HEARTS, DIAMONDS, CLUBS, SPADES };
enum CardRank { TWO, THREE, FOUR, FIVE, SIX, SEVEN, EIGHT, NINE, TEN, JACK, QUEEN, KING, ACE };

struct Card {
    enum CardSuit suit;
    enum CardRank rank;
};

void initDeck(struct Card deck[TOTAL_CARDS]) {
    int i;
    for (i = 0; i < TOTAL_CARDS; i++) {
        deck[i].suit = (enum CardSuit)(i % 4);
        deck[i].rank = (enum CardRank)((i / 4) % 13);
    }
}

void printCard(struct Card card) {
    printf("%c%c ", card.rank + '2', card.suit + 'A');
}

void printDeck(struct Card deck[TOTAL_CARDS]) {
    int i;
    for (i = 0; i < TOTAL_CARDS; i++) {
        printCard(deck[i]);
        if ((i + 1) % NUM_CARDS_PER_ROW == 0) {
            printf("\n");
        }
    }
}

void shuffleDeck(struct Card deck[TOTAL_CARDS]) {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < TOTAL_CARDS; i++) {
        j = rand() % TOTAL_CARDS;
        struct Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

int main() {
    struct Card deck[TOTAL_CARDS];
    initDeck(deck);
    printf("Shuffling deck...\n");
    shuffleDeck(deck);
    printf("Deck shuffled.\n");
    printDeck(deck);
    return 0;
}