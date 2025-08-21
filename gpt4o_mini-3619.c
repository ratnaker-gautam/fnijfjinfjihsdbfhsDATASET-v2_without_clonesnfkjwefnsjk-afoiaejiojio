//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DECK_SIZE 52
#define HAND_SIZE 5

// Function to generate a deck of cards
void createDeck(int deck[]) {
    for (int i = 0; i < DECK_SIZE; i++) {
        deck[i] = i;
    }
}

// Function to shuffle the deck
void shuffleDeck(int deck[]) {
    for (int i = 0; i < DECK_SIZE; i++) {
        int randIndex = rand() % DECK_SIZE;
        // Swap cards
        int temp = deck[i];
        deck[i] = deck[randIndex];
        deck[randIndex] = temp;
    }
}

// Function to display cards
void displayCards(int hand[]) {
    for (int i = 0; i < HAND_SIZE; i++) {
        int card = hand[i];
        int rank = card % 13;
        int suit = card / 13;

        char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
        char *ranks[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};

        printf("%s of %s\n", ranks[rank], suits[suit]);
    }
}

// Function to evaluate a simple poker hand
int evaluateHand(int hand[]) {
    int rankCount[13] = {0}; // Count of each rank
    int pairs = 0;
    int threeOfAKind = 0;
    
    for (int i = 0; i < HAND_SIZE; i++) {
        int rank = hand[i] % 13;
        rankCount[rank]++;
    }

    for (int i = 0; i < 13; i++) {
        if (rankCount[i] == 2) {
            pairs++;
        } else if (rankCount[i] == 3) {
            threeOfAKind++;
        }
    }

    if (threeOfAKind == 1 && pairs == 1) {
        return 3; // Full House
    } else if (threeOfAKind == 1) {
        return 2; // Three of a Kind
    } else if (pairs == 2) {
        return 1; // Two Pair
    } else if (pairs == 1) {
        return 0; // One Pair
    }

    return -1; // High Card
}

// Main game function
int main() {
    srand(time(NULL));

    int deck[DECK_SIZE];
    createDeck(deck);
    shuffleDeck(deck);

    int playerHand[HAND_SIZE];
    int dealerHand[HAND_SIZE];

    // Deal cards
    for (int i = 0; i < HAND_SIZE; i++) {
        playerHand[i] = deck[i];
        dealerHand[i] = deck[i + HAND_SIZE];
    }

    printf("Your hand:\n");
    displayCards(playerHand);

    printf("\nDealer's hand:\n");
    displayCards(dealerHand);

    int playerScore = evaluateHand(playerHand);
    int dealerScore = evaluateHand(dealerHand);

    printf("\nYour Score: %d\n", playerScore);
    printf("Dealer Score: %d\n", dealerScore);

    if (playerScore > dealerScore) {
        printf("You win!\n");
    } else if (playerScore < dealerScore) {
        printf("Dealer wins!\n");
    } else {
        printf("It's a tie!\n");
    }

    return 0;
}