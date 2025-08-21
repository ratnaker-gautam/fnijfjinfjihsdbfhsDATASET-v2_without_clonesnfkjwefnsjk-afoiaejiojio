//GEMINI-pro DATASET v1.0 Category: Poker Game ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Suit hearts
#define HEARTS 1
// Suit diamonds
#define DIAMONDS 2
// Suit clubs
#define CLUBS 3
// Suit spades
#define SPADES 4

// Rank ace
#define ACE 1
// Rank king
#define KING 13
// Rank queen
#define QUEEN 12
// Rank jack
#define JACK 11

// Structure to represent a card
typedef struct {
    int suit;
    int value;
} Card;

// Function to generate a random card
Card generate_card() {
    Card card;
    card.suit = rand() % 4 + 1;
    card.value = rand() % 13 + 1;
    return card;
}

// Function to print a card
void print_card(Card card) {
    char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
    char *values[] = {"Ace", "2", "3", "4", "5", "6", "7", "8", "9", "10", "Jack", "Queen", "King"};
    printf("%s of %s\n", values[card.value - 1], suits[card.suit - 1]);
}

// Function to compare two cards
int compare_cards(Card card1, Card card2) {
    if (card1.value == card2.value) {
        return 0;
    } else if (card1.value > card2.value) {
        return 1;
    } else {
        return -1;
    }
}

// Function to play a game of poker
void play_poker() {
    // Generate a deck of cards
    Card deck[52];
    for (int i = 0; i < 52; i++) {
        deck[i] = generate_card();
    }

    // Shuffle the deck
    for (int i = 0; i < 52; i++) {
        int r = rand() % 52;
        Card temp = deck[i];
        deck[i] = deck[r];
        deck[r] = temp;
    }

    // Deal the cards
    Card player1_hand[5];
    Card player2_hand[5];
    for (int i = 0; i < 5; i++) {
        player1_hand[i] = deck[i];
        player2_hand[i] = deck[i + 5];
    }

    // Print the player's hands
    printf("Player 1's hand:\n");
    for (int i = 0; i < 5; i++) {
        print_card(player1_hand[i]);
    }

    printf("\nPlayer 2's hand:\n");
    for (int i = 0; i < 5; i++) {
        print_card(player2_hand[i]);
    }

    // Compare the hands
    int result = compare_cards(player1_hand[0], player2_hand[0]);
    if (result == 0) {
        printf("Tie!");
    } else if (result > 0) {
        printf("Player 1 wins!");
    } else {
        printf("Player 2 wins!");
    }
}

int main() {
    // Plant the seed for the random number generator
    srand(time(NULL));

    // Play a game of poker
    play_poker();

    return 0;
}