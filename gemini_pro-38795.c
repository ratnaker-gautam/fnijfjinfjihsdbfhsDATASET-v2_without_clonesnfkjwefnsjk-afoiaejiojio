//GEMINI-pro DATASET v1.0 Category: Memory Game ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// A mind-bending representation of a card
typedef struct {
    int suit;   // 0=clubs, 1=diamonds, 2=hearts, 3=spades
    int rank;  // 2=2, ..., 14=ace
} Card;

// A deck of cards
Card deck[52];

// Initialize the deck
void init_deck() {
    int i, j;
    for (i = 0; i < 4; i++) {
        for (j = 2; j <= 14; j++) {
            deck[i * 13 + j - 2].suit = i;
            deck[i * 13 + j - 2].rank = j;
        }
    }
}

// Shuffle the deck
void shuffle_deck() {
    int i, j;
    Card temp;
    for (i = 0; i < 52; i++) {
        j = rand() % 52;
        temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

// Deal a card
Card deal_card() {
    return deck[rand() % 52];
}

// Print a card
void print_card(Card card) {
    char *suits[] = {"clubs", "diamonds", "hearts", "spades"};
    char *ranks[] = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "jack", "queen", "king", "ace"};
    printf("%s of %s\n", ranks[card.rank - 2], suits[card.suit]);
}

// Main game loop
void play_game() {
    Card card1, card2;
    int matches = 0;

    while (matches < 26) {
        // Deal two cards
        card1 = deal_card();
        card2 = deal_card();

        // Print the cards
        printf("Card 1: ");
        print_card(card1);
        printf("Card 2: ");
        print_card(card2);

        // Check for a match
        if (card1.suit == card2.suit && card1.rank == card2.rank) {
            printf("Match!\n");
            matches++;
        } else {
            printf("No match.\n");
        }
    }

    // Print the final score
    printf("Final score: %d\n", matches);
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the deck
    init_deck();

    // Shuffle the deck
    shuffle_deck();

    // Play the game
    play_game();

    return 0;
}