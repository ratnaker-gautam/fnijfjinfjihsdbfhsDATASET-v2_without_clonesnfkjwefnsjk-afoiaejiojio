//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_CARDS 5
#define DECK_SIZE 52

typedef struct {
    char *suit;
    char *rank;
} Card;

const char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
const char *ranks[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};

Card deck[DECK_SIZE];
Card playerHand[NUM_CARDS];
Card computerHand[NUM_CARDS];

void initializeDeck() {
    int index = 0;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 13; j++) {
            deck[index].suit = (char *)suits[i];
            deck[index].rank = (char *)ranks[j];
            index++;
        }
    }
}

void shuffleDeck() {
    srand(time(NULL));
    for (int i = 0; i < DECK_SIZE; i++) {
        int j = rand() % DECK_SIZE;
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void dealHands() {
    for (int i = 0; i < NUM_CARDS; i++) {
        playerHand[i] = deck[i];
        computerHand[i] = deck[NUM_CARDS + i];
    }
}

void printHand(Card hand[]) {
    for (int i = 0; i < NUM_CARDS; i++) {
        printf("%s of %s\n", hand[i].rank, hand[i].suit);
    }
}

int evaluateHand(Card hand[]) {
    int rankCount[13] = {0};
    for (int i = 0; i < NUM_CARDS; i++) {
        for (int j = 0; j < 13; j++) {
            if (strcmp(hand[i].rank, ranks[j]) == 0) {
                rankCount[j]++;
            }
        }
    }

    int pairs = 0, threeOfAKind = 0, fourOfAKind = 0;
    for (int k = 0; k < 13; k++) {
        if (rankCount[k] == 2) pairs++;
        if (rankCount[k] == 3) threeOfAKind++;
        if (rankCount[k] == 4) fourOfAKind++;
    }

    if (fourOfAKind > 0) return 7; // Four of a Kind
    if (threeOfAKind > 0 && pairs > 0) return 6; // Full House
    if (threeOfAKind > 0) return 3; // Three of a Kind
    if (pairs > 1) return 2; // Two Pair
    if (pairs == 1) return 1; // One Pair
    return 0; // High Card
}

void displayWinner(int playerScore, int computerScore) {
    printf("\n--- Final Comparison ---\n");
    printf("Your hand score: %d\n", playerScore);
    printf("Computer's hand score: %d\n", computerScore);
    if (playerScore > computerScore) {
        printf("You win!\n");
    } else if (computerScore > playerScore) {
        printf("Computer wins!\n");
    } else {
        printf("It's a tie!\n");
    }
}

int main() {
    initializeDeck();
    shuffleDeck();
    dealHands();

    printf("Your hand:\n");
    printHand(playerHand);
    int playerScore = evaluateHand(playerHand);

    printf("\nComputer's hand:\n");
    printHand(computerHand);
    int computerScore = evaluateHand(computerHand);

    displayWinner(playerScore, computerScore);
    
    return 0;
}