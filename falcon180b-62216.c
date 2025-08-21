//Falcon-180B DATASET v1.0 Category: Poker Game ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_OF_CARDS 52
#define NUM_OF_PLAYERS 2

void shuffleDeck(int deck[]) {
    int i, j, temp;
    for (i = 0; i < NUM_OF_CARDS; i++) {
        for (j = i + 1; j < NUM_OF_CARDS; j++) {
            if (deck[i] > deck[j]) {
                temp = deck[i];
                deck[i] = deck[j];
                deck[j] = temp;
            }
        }
    }
}

void dealCards(int deck[], int player[], int numOfCards) {
    int i;
    for (i = 0; i < numOfCards; i++) {
        player[i] = deck[i];
    }
}

void displayHand(int hand[], int numOfCards) {
    int i;
    for (i = 0; i < numOfCards; i++) {
        printf("%d ", hand[i]);
    }
    printf("\n");
}

int getCardValue(int card) {
    switch (card) {
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            return 5;
        case 7:
        case 8:
        case 9:
            return 8;
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
            return 10;
        default:
            return 11;
    }
}

int getHandValue(int hand[], int numOfCards) {
    int value = 0;
    int i;
    for (i = 0; i < numOfCards; i++) {
        value += getCardValue(hand[i]);
    }
    return value;
}

int compareHands(int hand1[], int hand2[], int numOfCards) {
    int i;
    for (i = 0; i < numOfCards; i++) {
        if (getCardValue(hand1[i]) > getCardValue(hand2[i])) {
            return 1;
        } else if (getCardValue(hand1[i]) < getCardValue(hand2[i])) {
            return -1;
        }
    }
    return 0;
}

int main() {
    int deck[NUM_OF_CARDS], player1[NUM_OF_CARDS], player2[NUM_OF_CARDS];
    int numOfCards = NUM_OF_CARDS / NUM_OF_PLAYERS;
    int i, j, player, value1, value2;
    srand(time(NULL));

    // Shuffle the deck
    shuffleDeck(deck);

    // Deal the cards
    dealCards(deck, player1, numOfCards);
    dealCards(deck, player2, numOfCards);

    // Display the hands
    printf("Player 1's hand:\n");
    displayHand(player1, numOfCards);
    printf("Player 2's hand:\n");
    displayHand(player2, numOfCards);

    // Determine the winner
    player = 1;
    value1 = getHandValue(player1, numOfCards);
    value2 = getHandValue(player2, numOfCards);
    if (value1 > value2) {
        printf("Player 1 wins!\n");
    } else if (value1 < value2) {
        printf("Player 2 wins!\n");
    } else {
        printf("It's a tie!\n");
    }

    return 0;
}