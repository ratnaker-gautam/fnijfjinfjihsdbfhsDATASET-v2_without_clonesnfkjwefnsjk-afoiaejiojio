//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_CARDS 52
#define NUM_SUITS 4
#define NUM_RANKS 13
#define HAND_SIZE 5

typedef struct {
    int rank;
    int suit;
} Card;

Card deck[NUM_CARDS];
Card playerHand[HAND_SIZE];
Card dealerHand[HAND_SIZE];

void initializeDeck() {
    for (int suit = 0; suit < NUM_SUITS; suit++) {
        for (int rank = 0; rank < NUM_RANKS; rank++) {
            deck[suit * NUM_RANKS + rank].rank = rank + 1;
            deck[suit * NUM_RANKS + rank].suit = suit;
        }
    }
}

void shuffleDeck() {
    for (int i = 0; i < NUM_CARDS; i++) {
        int randIndex = rand() % NUM_CARDS;
        Card temp = deck[i];
        deck[i] = deck[randIndex];
        deck[randIndex] = temp;
    }
}

void dealHands() {
    for (int i = 0; i < HAND_SIZE; i++) {
        playerHand[i] = deck[i];
        dealerHand[i] = deck[i + HAND_SIZE];
    }
}

void printCard(Card card) {
    const char *ranks[] = { "A", "2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K" };
    const char *suits[] = { "Hearts", "Diamonds", "Clubs", "Spades" };
    printf("%s of %s\n", ranks[card.rank - 1], suits[card.suit]);
}

void printHand(Card hand[]) {
    for (int i = 0; i < HAND_SIZE; i++) {
        printCard(hand[i]);
    }
}

int evaluateHand(Card hand[]) {
    // Basic evaluation to check if there's a pair
    int rankCount[NUM_RANKS + 1] = {0};
    for (int i = 0; i < HAND_SIZE; i++) {
        rankCount[hand[i].rank]++;
    }
    for (int i = 1; i <= NUM_RANKS; i++) {
        if (rankCount[i] == 2) {
            return 2; // Pair found
        }
    }
    return 0; // No pairs
}

void playerTurn() {
    int choice;
    printf("Your hand:\n");
    printHand(playerHand);
    printf("1. Keep your hand\n");
    printf("2. Draw a new hand\n");
    printf("Choose an option: ");
    scanf("%d", &choice);
    
    if (choice == 2) {
        // Replace the entire hand with new cards
        printf("Drawing new cards...\n");
        for (int i = 0; i < HAND_SIZE; i++) {
            playerHand[i] = deck[HAND_SIZE + i + rand() % (NUM_CARDS - HAND_SIZE)];
        }
        printf("New hand:\n");
        printHand(playerHand);
    }
}

void dealerTurn() {
    printf("Dealer's hand before evaluation:\n");
    printHand(dealerHand);
}

void determineWinner() {
    int playerScore = evaluateHand(playerHand);
    int dealerScore = evaluateHand(dealerHand);

    printf("Player score: %d\n", playerScore);
    printf("Dealer score: %d\n", dealerScore);

    if (playerScore > dealerScore) {
        printf("You win!\n");
    } else if (playerScore < dealerScore) {
        printf("Dealer wins!\n");
    } else {
        printf("It's a tie!\n");
    }
}

int main() {
    srand(time(NULL));
    initializeDeck();
    shuffleDeck();
    dealHands();
    
    playerTurn();
    dealerTurn();
    determineWinner();

    return 0;
}