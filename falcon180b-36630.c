//Falcon-180B DATASET v1.0 Category: Poker Game ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARDS 52
#define NUM_PLAYERS 2
#define NUM_ROUNDS 5

typedef struct {
    char suit;
    char rank;
} Card;

void shuffleDeck(Card deck[MAX_CARDS]) {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < MAX_CARDS; i++) {
        deck[i].suit = 'A' + rand() % 4;
        deck[i].rank = '2' + rand() % 13;
    }
}

void dealCard(Card deck[MAX_CARDS], int *cardIndex, Card hand[7]) {
    hand[*cardIndex] = deck[*cardIndex];
    *cardIndex += 1;
}

int compareHands(Card hand1[7], Card hand2[7]) {
    int i;
    for (i = 0; i < 5; i++) {
        if (hand1[i].rank > hand2[i].rank) {
            return 1;
        } else if (hand1[i].rank < hand2[i].rank) {
            return -1;
        }
    }
    return 0;
}

void printHand(Card hand[7]) {
    int i;
    for (i = 0; i < 5; i++) {
        printf("%c%c ", hand[i].suit, hand[i].rank);
    }
    printf("\n");
}

int main() {
    Card deck[MAX_CARDS];
    Card hand1[7], hand2[7];
    int cardIndex = 0, playerWins = 0, computerWins = 0;

    shuffleDeck(deck);

    printf("Welcome to the C Poker Game!\n");

    while (playerWins < NUM_ROUNDS && computerWins < NUM_ROUNDS) {
        int i;
        for (i = 0; i < 5; i++) {
            dealCard(deck, &cardIndex, hand1);
            dealCard(deck, &cardIndex, hand2);
        }

        printf("Player's hand: ");
        printHand(hand1);
        printf("Computer's hand: ");
        printHand(hand2);

        int result = compareHands(hand1, hand2);

        if (result == 1) {
            printf("Player wins!\n");
            playerWins += 1;
        } else if (result == -1) {
            printf("Computer wins!\n");
            computerWins += 1;
        } else {
            printf("It's a draw.\n");
        }
    }

    if (playerWins == NUM_ROUNDS) {
        printf("You win the game!\n");
    } else {
        printf("You lose the game.\n");
    }

    return 0;
}