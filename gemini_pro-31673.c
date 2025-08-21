//GEMINI-pro DATASET v1.0 Category: Poker Game ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void) {
    // Initialize random number generator
    srand(time(NULL));

    // Create a deck of cards
    char deck[52] = {
        '2', '3', '4', '5', '6', '7', '8', '9', '10', 'J', 'Q', 'K', 'A',
        '2', '3', '4', '5', '6', '7', '8', '9', '10', 'J', 'Q', 'K', 'A',
        '2', '3', '4', '5', '6', '7', '8', '9', '10', 'J', 'Q', 'K', 'A',
        '2', '3', '4', '5', '6', '7', '8', '9', '10', 'J', 'Q', 'K', 'A'
    };

    // Shuffle the deck
    for (int i = 0; i < 52; i++) {
        int r = rand() % 52;
        char temp = deck[i];
        deck[i] = deck[r];
        deck[r] = temp;
    }

    // Deal the cards
    char player1[5];
    char player2[5];
    for (int i = 0; i < 5; i++) {
        player1[i] = deck[i];
        player2[i] = deck[i + 5];
    }

    // Evaluate the hands
    int player1Value = evaluateHand(player1);
    int player2Value = evaluateHand(player2);

    // Print the results
    printf("Player 1: %s (%d)\n", player1, player1Value);
    printf("Player 2: %s (%d)\n", player2, player2Value);

    if (player1Value > player2Value) {
        printf("Player 1 wins!\n");
    } else if (player1Value < player2Value) {
        printf("Player 2 wins!\n");
    } else {
        printf("Tie!\n");
    }

    return 0;
}

int evaluateHand(char hand[]) {
    // Check for a straight
    if (isStraight(hand)) {
        return 4;
    }

    // Check for a flush
    if (isFlush(hand)) {
        return 5;
    }

    // Check for a full house
    if (isFullHouse(hand)) {
        return 6;
    }

    // Check for a four of a kind
    if (isFourOfAKind(hand)) {
        return 7;
    }

    // Check for a three of a kind
    if (isThreeOfAKind(hand)) {
        return 3;
    }

    // Check for two pairs
    if (isTwoPair(hand)) {
        return 2;
    }

    // Check for one pair
    if (isOnePair(hand)) {
        return 1;
    }

    // Otherwise, the hand is high card
    return 0;
}

int isStraight(char hand[]) {
    // Sort the hand
    for (int i = 0; i < 4; i++) {
        for (int j = i + 1; j < 5; j++) {
            if (hand[i] > hand[j]) {
                char temp = hand[i];
                hand[i] = hand[j];
                hand[j] = temp;
            }
        }
    }

    // Check for a straight
    for (int i = 0; i < 4; i++) {
        if (hand[i] + 1 != hand[i + 1]) {
            return 0;
        }
    }

    return 1;
}

int isFlush(char hand[]) {
    // Check for a flush
    for (int i = 0; i < 4; i++) {
        if (hand[i] / 4 != hand[i + 1] / 4) {
            return 0;
        }
    }

    return 1;
}

int isFullHouse(char hand[]) {
    // Check for a full house
    if (hand[0] == hand[1] && hand[1] == hand[2] && hand[3] == hand[4]) {
        return 1;
    } else if (hand[0] == hand[1] && hand[2] == hand[3] && hand[3] == hand[4]) {
        return 1;
    } else {
        return 0;
    }
}

int isFourOfAKind(char hand[]) {
    // Check for a four of a kind
    for (int i = 0; i < 4; i++) {
        if (hand[i] == hand[i + 1] && hand[i + 1] == hand[i + 2] && hand[i + 2] == hand[i + 3]) {
            return 1;
        }
    }

    return 0;
}

int isThreeOfAKind(char hand[]) {
    // Check for a three of a kind
    for (int i = 0; i < 4; i++) {
        if (hand[i] == hand[i + 1] && hand[i + 1] == hand[i + 2]) {
            return 1;
        }
    }

    return 0;
}

int isTwoPair(char hand[]) {
    // Check for two pair
    int pairs = 0;
    for (int i = 0; i < 4; i++) {
        if (hand[i] == hand[i + 1]) {
            pairs++;
        }
    }

    return pairs >= 2;
}

int isOnePair(char hand[]) {
    // Check for one pair
    for (int i = 0; i < 4; i++) {
        if (hand[i] == hand[i + 1]) {
            return 1;
        }
    }

    return 0;
}