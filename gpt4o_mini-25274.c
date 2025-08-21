//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_CARDS 52
#define HAND_SIZE 5

// Card structure
typedef struct {
    char *rank;
    char *suit;
} Card;

// Deck of cards
Card deck[NUM_CARDS];

// Function prototypes
void initializeDeck();
void shuffleDeck();
void dealHand(Card hand[HAND_SIZE]);
void printHand(Card hand[HAND_SIZE]);
int evaluateHand(Card hand[HAND_SIZE]);

// Main function
int main() {
    Card hand[HAND_SIZE];
    int playAgain = 1;

    // Initialize the deck and shuffle
    initializeDeck();
    shuffleDeck();

    while (playAgain) {
        // Deal a hand to the player
        dealHand(hand);
        
        // Print the player's hand
        printf("Your hand:\n");
        printHand(hand);
        
        // Evaluate the hand
        int handValue = evaluateHand(hand);
        printf("Hand value: %d\n", handValue);
        
        // Prompt to play again
        printf("Would you like to play again? (1: Yes, 0: No): ");
        scanf("%d", &playAgain);
    }

    printf("Thank you for playing!\n");
    return 0;
}

// Initialize the deck with ranks and suits
void initializeDeck() {
    const char *ranks[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};
    const char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
    
    int k = 0;
    for (int i = 0; i < 13; i++) {
        for (int j = 0; j < 4; j++) {
            deck[k].rank = (char *)ranks[i];
            deck[k].suit = (char *)suits[j];
            k++;
        }
    }
}

// Shuffle the deck of cards
void shuffleDeck() {
    srand(time(NULL));
    for (int i = 0; i < NUM_CARDS; i++) {
        int randIndex = rand() % NUM_CARDS;
        Card temp = deck[i];
        deck[i] = deck[randIndex];
        deck[randIndex] = temp;
    }
}

// Deal a hand of cards
void dealHand(Card hand[HAND_SIZE]) {
    for (int i = 0; i < HAND_SIZE; i++) {
        hand[i] = deck[i];
    }
}

// Print the player's hand
void printHand(Card hand[HAND_SIZE]) {
    for (int i = 0; i < HAND_SIZE; i++) {
        printf("%s of %s\n", hand[i].rank, hand[i].suit);
    }
}

// Evaluate the hand and return a basic hand value
int evaluateHand(Card hand[HAND_SIZE]) {
    // For simplicity, we'll just return the sum of ranks where A=14, K=13, Q=12, J=11, and 2-10 correspond to their values
    int value = 0;
    for (int i = 0; i < HAND_SIZE; i++) {
        if (strcmp(hand[i].rank, "A") == 0) value += 14;
        else if (strcmp(hand[i].rank, "K") == 0) value += 13;
        else if (strcmp(hand[i].rank, "Q") == 0) value += 12;
        else if (strcmp(hand[i].rank, "J") == 0) value += 11;
        else value += atoi(hand[i].rank);
    }
    return value;
}