//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DECK_SIZE 52
#define HAND_SIZE 5

typedef struct {
    char *suit;
    char *value;
} Card;

Card deck[DECK_SIZE];
Card playerHand[HAND_SIZE];
Card dealerHand[HAND_SIZE];

void initializeDeck() {
    char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
    char *values[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};
    
    int index = 0;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 13; j++) {
            deck[index].suit = suits[i];
            deck[index].value = values[j];
            index++;
        }
    }
}

void shuffleDeck() {
    srand(time(NULL));
    for (int i = 0; i < DECK_SIZE; i++) {
        int randomIndex = rand() % DECK_SIZE;
        Card temp = deck[i];
        deck[i] = deck[randomIndex];
        deck[randomIndex] = temp;
    }
}

void dealHands() {
    for (int i = 0; i < HAND_SIZE; i++) {
        playerHand[i] = deck[i];
        dealerHand[i] = deck[i + HAND_SIZE];
    }
}

void printHand(Card hand[]) {
    for (int i = 0; i < HAND_SIZE; i++) {
        printf("%s of %s\n", hand[i].value, hand[i].suit);
    }
}

int compareHands() {
    // For simplicity, let's assume A is high and we compare only the first card
    int playerValue = playerHand[HAND_SIZE - 1].value[0] - '0'; // assuming values are numeric
    int dealerValue = dealerHand[HAND_SIZE - 1].value[0] - '0';

    if (playerValue > dealerValue) return 1;
    if (playerValue < dealerValue) return -1;
    return 0;
}

int main() {
    printf("Welcome to the Grateful Poker Game!\n");
    initializeDeck();
    shuffleDeck();
    dealHands();

    printf("\nYour hand:\n");
    printHand(playerHand);
    
    printf("\nDealer's hand:\n");
    printHand(dealerHand);

    int result = compareHands();
    if (result > 0) {
        printf("\nCongratulations! You win!\n\n");
    } else if (result < 0) {
        printf("\nThe dealer wins! Better luck next time!\n\n");
    } else {
        printf("\nIt's a tie!\n\n");
    }

    printf("Thanks for playing! We appreciate your time.\n");
    return 0;
}