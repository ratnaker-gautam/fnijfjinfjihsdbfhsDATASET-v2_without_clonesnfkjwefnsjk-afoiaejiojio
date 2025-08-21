//GPT-4o-mini DATASET v1.0 Category: Game ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARDS 52
#define HAND_SIZE 5

typedef struct {
    char *suit;
    char *rank;
} Card;

Card deck[MAX_CARDS];
Card playerHand[HAND_SIZE];

void initializeDeck() {
    char *suits[] = { "Hearts", "Diamonds", "Clubs", "Spades" };
    char *ranks[] = { "2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A" };

    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 13; j++) {
            deck[i * 13 + j].suit = suits[i];
            deck[i * 13 + j].rank = ranks[j];
        }
    }
}

void shuffleDeck() {
    srand(time(0));
    for (int i = 0; i < MAX_CARDS; i++) {
        int j = rand() % MAX_CARDS;
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void dealHand() {
    for (int i = 0; i < HAND_SIZE; i++) {
        playerHand[i] = deck[i];
    }
}

void displayHand() {
    printf("Your hand:\n");
    for (int i = 0; i < HAND_SIZE; i++) {
        printf("%s of %s\n", playerHand[i].rank, playerHand[i].suit);
    }
}

int main() {
    printf("Welcome to the Card Game!\n");
    
    initializeDeck();
    shuffleDeck();
    dealHand();
    displayHand();

    printf("Would you like to play again? (y/n): ");
    char choice;
    scanf(" %c", &choice);

    while (choice == 'y' || choice == 'Y') {
        shuffleDeck();
        dealHand();
        displayHand();
        printf("Would you like to play again? (y/n): ");
        scanf(" %c", &choice);
    }

    printf("Thank you for playing!\n");
    return 0;
}