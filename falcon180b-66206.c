//Falcon-180B DATASET v1.0 Category: Poker Game ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct card {
    char suit;
    char rank;
} Card;

void initDeck(Card deck[]) {
    int i;
    for (i = 0; i < 52; i++) {
        deck[i].suit = 'c' + (i % 13);
        deck[i].rank = '2' + (i / 13);
    }
}

void shuffleDeck(Card deck[]) {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < 52; i++) {
        j = rand() % 52;
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void dealCard(Card deck[], int *topCard, Card hand[]) {
    if (*topCard >= 52) {
        printf("Out of cards.\n");
        exit(0);
    }
    hand[*topCard] = deck[*topCard];
    (*topCard)++;
}

int compareCards(Card card1, Card card2) {
    if (card1.rank > card2.rank)
        return 1;
    else if (card1.rank < card2.rank)
        return -1;
    else {
        if (card1.suit > card2.suit)
            return 1;
        else if (card1.suit < card2.suit)
            return -1;
        else
            return 0;
    }
}

void sortHand(Card hand[]) {
    int i, j;
    for (i = 0; i < 5; i++) {
        for (j = i + 1; j < 5; j++) {
            if (compareCards(hand[i], hand[j]) > 0) {
                Card temp = hand[i];
                hand[i] = hand[j];
                hand[j] = temp;
            }
        }
    }
}

void printHand(Card hand[]) {
    int i;
    for (i = 0; i < 5; i++) {
        printf("%c%c ", hand[i].rank, hand[i].suit);
    }
    printf("\n");
}

int main() {
    Card deck[52], hand[5];
    int topCard = 0, i;

    initDeck(deck);
    shuffleDeck(deck);

    for (i = 0; i < 5; i++)
        dealCard(deck, &topCard, hand);

    sortHand(hand);
    printHand(hand);

    return 0;
}