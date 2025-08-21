//Falcon-180B DATASET v1.0 Category: Poker Game ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DECK_SIZE 52
#define NUM_PLAYERS 2
#define NUM_CARDS_PER_PLAYER 5

typedef struct {
    int value;
    char suit;
} Card;

void shuffleDeck(Card deck[DECK_SIZE]) {
    srand(time(NULL));
    for (int i = 0; i < DECK_SIZE; i++) {
        int randomValue = rand() % 13 + 1;
        deck[i].value = randomValue;
        switch (randomValue) {
            case 1:
                deck[i].suit = 'A';
                break;
            case 11:
                deck[i].suit = 'J';
                break;
            case 12:
                deck[i].suit = 'Q';
                break;
            case 13:
                deck[i].suit = 'K';
                break;
            default:
                deck[i].suit = (char) ('A' + randomValue - 1);
                break;
        }
    }
}

void dealCards(Card deck[DECK_SIZE], Card hand[NUM_CARDS_PER_PLAYER]) {
    int cardIndex = 0;
    for (int i = 0; i < NUM_CARDS_PER_PLAYER; i++) {
        hand[i].value = deck[cardIndex].value;
        hand[i].suit = deck[cardIndex].suit;
        cardIndex++;
    }
}

int evaluateHand(Card hand[NUM_CARDS_PER_PLAYER]) {
    int totalValue = 0;
    for (int i = 0; i < NUM_CARDS_PER_PLAYER; i++) {
        totalValue += hand[i].value;
    }
    return totalValue;
}

int main() {
    Card deck[DECK_SIZE];
    shuffleDeck(deck);

    Card player1Hand[NUM_CARDS_PER_PLAYER];
    Card player2Hand[NUM_CARDS_PER_PLAYER];

    dealCards(deck, player1Hand);
    dealCards(deck, player2Hand);

    int player1Total = evaluateHand(player1Hand);
    int player2Total = evaluateHand(player2Hand);

    printf("Player 1 total: %d\n", player1Total);
    printf("Player 2 total: %d\n", player2Total);

    if (player1Total > player2Total) {
        printf("Player 1 wins!\n");
    } else if (player2Total > player1Total) {
        printf("Player 2 wins!\n");
    } else {
        printf("It's a tie!\n");
    }

    return 0;
}