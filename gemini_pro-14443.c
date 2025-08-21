//GEMINI-pro DATASET v1.0 Category: Poker Game ; Style: enthusiastic
// Let's embark on a thrilling poker adventure with this C program!

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Suit and rank enums for cards
enum suit { HEARTS, DIAMONDS, CLUBS, SPADES };
enum rank { TWO, THREE, FOUR, FIVE, SIX, SEVEN, EIGHT, NINE, TEN, JACK, QUEEN, KING, ACE };

// Structure representing a single card
typedef struct {
    enum suit suit;
    enum rank rank;
} card;

// Array of strings for rank names
char *rank_names[] = {"Two", "Three", "Four", "Five", "Six", "Seven", "Eight", "Nine", "Ten", "Jack", "Queen", "King", "Ace"};

// Array of strings for suit names
char *suit_names[] = {"Hearts", "Diamonds", "Clubs", "Spades"};

// Function to initialize the deck with 52 cards
void initialize_deck(card deck[]) {
    int i = 0;
    for (enum suit suit = HEARTS; suit <= SPADES; suit++) {
        for (enum rank rank = TWO; rank <= ACE; rank++) {
            deck[i].suit = suit;
            deck[i++].rank = rank;
        }
    }
}

// Function to shuffle the deck
void shuffle_deck(card deck[]) {
    srand(time(NULL));
    for (int i = 0; i < 52; i++) {
        int r = rand() % 52;
        card temp = deck[i];
        deck[i] = deck[r];
        deck[r] = temp;
    }
}

// Function to deal the cards to players
void deal_cards(card deck[], card hand1[], card hand2[]) {
    int i = 0;
    while (i < 10) {
        hand1[i] = deck[i++];
        hand2[i] = deck[i++];
    }
}

// Function to print a single card
void print_card(card card) {
    printf("%s of %s\n", rank_names[card.rank], suit_names[card.suit]);
}

// Function to print the player's hands
void print_hands(card hand1[], card hand2[]) {
    printf("Player 1's Hand:\n");
    for (int i = 0; i < 10; i++) {
        print_card(hand1[i]);
    }

    printf("Player 2's Hand:\n");
    for (int i = 0; i < 10; i++) {
        print_card(hand2[i]);
    }
}

// Main function where the poker game unfolds
int main() {
    // Initialize the deck of cards
    card deck[52];
    initialize_deck(deck);

    // Shuffle the deck
    shuffle_deck(deck);

    // Deal the cards to two players
    card hand1[10], hand2[10];
    deal_cards(deck, hand1, hand2);

    // Print the players' hands
    print_hands(hand1, hand2);

    return 0;
}