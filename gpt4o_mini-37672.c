//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define DECK_SIZE 52
#define HAND_SIZE 5

typedef struct {
    char* suit;
    char* rank;
} Card;

const char* suits[] = { "Hearts", "Diamonds", "Clubs", "Spades" };
const char* ranks[] = { "2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A" };

Card deck[DECK_SIZE];
Card playerHand[HAND_SIZE];
Card computerHand[HAND_SIZE];

// Function to initialize the deck with cards.
void initializeDeck() {
    int index = 0;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 13; j++) {
            deck[index].suit = suits[i];
            deck[index].rank = ranks[j];
            index++;
        }
    }
}

// Function to shuffle the deck.
void shuffleDeck() {
    srand(time(NULL));
    for (int i = 0; i < DECK_SIZE; i++) {
        int j = rand() % DECK_SIZE;
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

// Function to deal hands to player and computer.
void dealHands() {
    for (int i = 0; i < HAND_SIZE; i++) {
        playerHand[i] = deck[i];
        computerHand[i] = deck[HAND_SIZE + i];
    }
}

// Function to display a hand of cards.
void displayHand(Card* hand) {
    for (int i = 0; i < HAND_SIZE; i++) {
        printf("%s of %s\n", hand[i].rank, hand[i].suit);
    }
}

// Simple evaluation for poker hand - just high card for now.
int evaluateHand(Card* hand) {
    int highCardIndex = -1;
    for (int i = 0; i < HAND_SIZE; i++) {
        for (int j = 0; j < 13; j++) {
            if (strcmp(hand[i].rank, ranks[j]) == 0) {
                if (highCardIndex == -1 || j > highCardIndex) {
                    highCardIndex = j;
                }
                break;
            }
        }
    }
    return highCardIndex;
}

// Function to declare the winner based on high card
void declareWinner(int playerScore, int computerScore) {
    printf("Your highest card: %s\n", ranks[playerScore]);
    printf("Computer's highest card: %s\n", ranks[computerScore]);

    if (playerScore > computerScore) {
        printf("You win!\n");
    } else if (computerScore > playerScore) {
        printf("Computer wins!\n");
    } else {
        printf("It's a tie!\n");
    }
}

// Main game function
int main() {
    printf("Welcome to the Pocket Poker Game!\n");

    initializeDeck();
    shuffleDeck();
    dealHands();

    printf("\nYour hand:\n");
    displayHand(playerHand);

    printf("\nComputer's hand:\n");
    displayHand(computerHand);

    int playerScore = evaluateHand(playerHand);
    int computerScore = evaluateHand(computerHand);

    declareWinner(playerScore, computerScore);

    return 0;
}