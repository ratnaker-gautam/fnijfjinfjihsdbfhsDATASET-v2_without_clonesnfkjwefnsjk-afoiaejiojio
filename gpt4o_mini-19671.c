//GPT-4o-mini DATASET v1.0 Category: Poker Game ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DECK_SIZE 52
#define HAND_SIZE 5

// Structure to represent a card
typedef struct {
    char suit;
    int value;
} Card;

// Function to initialize a deck of cards
void initializeDeck(Card deck[]) {
    char suits[] = {'H', 'D', 'C', 'S'};
    for (int i = 0, k = 0; i < 4; i++) {
        for (int j = 1; j <= 13; j++) {
            deck[k].suit = suits[i];
            deck[k].value = j;
            k++;
        }
    }
}

// Function to shuffle the deck
void shuffleDeck(Card deck[]) {
    for (int i = 0; i < DECK_SIZE; i++) {
        int r = rand() % DECK_SIZE;
        Card temp = deck[i];
        deck[i] = deck[r];
        deck[r] = temp;
    }
}

// Function to deal a hand of cards
void dealHand(Card deck[], Card hand[], int* index) {
    for (int i = 0; i < HAND_SIZE; i++) {
        hand[i] = deck[(*index)++];
    }
}

// Function to calculate the score of a hand
int calculateScore(Card hand[]) {
    int score = 0;
    for (int i = 0; i < HAND_SIZE; i++) {
        score += hand[i].value;
    }
    return score;
}

// Function to display a hand of cards
void displayHand(Card hand[]) {
    for (int i = 0; i < HAND_SIZE; i++) {
        printf("%d%c ", hand[i].value, hand[i].suit);
    }
    printf("\n");
}

int main() {
    Card deck[DECK_SIZE];
    Card player1Hand[HAND_SIZE], player2Hand[HAND_SIZE];
    int index = 0;

    srand(time(NULL));  // Seed for random number generation

    initializeDeck(deck);
    shuffleDeck(deck);

    // Deal hands to the players
    dealHand(deck, player1Hand, &index);
    dealHand(deck, player2Hand, &index);

    // Display the hands
    printf("Player 1 Hand: ");
    displayHand(player1Hand);
    
    printf("Player 2 Hand: ");
    displayHand(player2Hand);

    // Calculate scores
    int player1Score = calculateScore(player1Hand);
    int player2Score = calculateScore(player2Hand);

    printf("Player 1 Score: %d\n", player1Score);
    printf("Player 2 Score: %d\n", player2Score);

    // Determine winner
    if (player1Score > player2Score) {
        printf("Player 1 wins!\n");
    } else if (player2Score > player1Score) {
        printf("Player 2 wins!\n");
    } else {
        printf("It's a tie!\n");
    }

    return 0;
}