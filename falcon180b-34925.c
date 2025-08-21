//Falcon-180B DATASET v1.0 Category: Poker Game ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DECK_SIZE 52
#define NUM_PLAYERS 2
#define NUM_CARDS_DEALT 5

typedef struct {
    char suit;
    char rank;
} Card;

void shuffleDeck(Card deck[DECK_SIZE]) {
    int i, j;
    for (i = 0; i < DECK_SIZE; i++) {
        j = rand() % DECK_SIZE;
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void dealCard(Card deck[DECK_SIZE], int *cardIndex, Card hand[NUM_CARDS_DEALT]) {
    hand[*cardIndex] = deck[*cardIndex];
    (*cardIndex)++;
}

int compareHands(Card hand1[NUM_CARDS_DEALT], Card hand2[NUM_CARDS_DEALT]) {
    int i;
    for (i = 0; i < NUM_CARDS_DEALT; i++) {
        if (hand1[i].rank > hand2[i].rank) {
            return 1;
        } else if (hand1[i].rank < hand2[i].rank) {
            return -1;
        }
    }
    return 0;
}

void printHand(Card hand[NUM_CARDS_DEALT]) {
    int i;
    for (i = 0; i < NUM_CARDS_DEALT; i++) {
        printf("%c%c ", hand[i].rank, hand[i].suit);
    }
    printf("\n");
}

int main() {
    Card deck[DECK_SIZE];
    int cardIndex = 0;
    srand(time(NULL));
    shuffleDeck(deck);

    Card player1Hand[NUM_CARDS_DEALT];
    Card player2Hand[NUM_CARDS_DEALT];

    int i;
    for (i = 0; i < NUM_CARDS_DEALT; i++) {
        dealCard(deck, &cardIndex, player1Hand);
        dealCard(deck, &cardIndex, player2Hand);
    }

    printf("Player 1 hand: ");
    printHand(player1Hand);
    printf("Player 2 hand: ");
    printHand(player2Hand);

    int result = compareHands(player1Hand, player2Hand);

    if (result == 1) {
        printf("Player 1 wins!\n");
    } else if (result == -1) {
        printf("Player 2 wins!\n");
    } else {
        printf("It's a tie!\n");
    }

    return 0;
}