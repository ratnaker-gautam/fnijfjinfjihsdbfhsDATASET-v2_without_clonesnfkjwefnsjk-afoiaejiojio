//GEMINI-pro DATASET v1.0 Category: Poker Game ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the suits and ranks of a standard deck of cards.
enum suit { CLUBS, DIAMONDS, HEARTS, SPADES };
enum rank { TWO, THREE, FOUR, FIVE, SIX, SEVEN, EIGHT, NINE, TEN, JACK, QUEEN, KING, ACE };

// Define the structure of a card.
struct card {
    enum suit suit;
    enum rank rank;
};

// Define the structure of a hand of cards.
struct hand {
    struct card cards[5];
};

// Function to generate a random card.
struct card generate_card() {
    struct card card;
    card.suit = rand() % 4;
    card.rank = rand() % 13;
    return card;
}

// Function to generate a random hand of cards.
struct hand generate_hand() {
    struct hand hand;
    for (int i = 0; i < 5; i++) {
        hand.cards[i] = generate_card();
    }
    return hand;
}

// Function to print a card.
void print_card(struct card card) {
    char suit_char;
    switch (card.suit) {
        case CLUBS:
            suit_char = 'C';
            break;
        case DIAMONDS:
            suit_char = 'D';
            break;
        case HEARTS:
            suit_char = 'H';
            break;
        case SPADES:
            suit_char = 'S';
            break;
    }
    char rank_char;
    switch (card.rank) {
        case TWO:
            rank_char = '2';
            break;
        case THREE:
            rank_char = '3';
            break;
        case FOUR:
            rank_char = '4';
            break;
        case FIVE:
            rank_char = '5';
            break;
        case SIX:
            rank_char = '6';
            break;
        case SEVEN:
            rank_char = '7';
            break;
        case EIGHT:
            rank_char = '8';
            break;
        case NINE:
            rank_char = '9';
            break;
        case TEN:
            rank_char = 'T';
            break;
        case JACK:
            rank_char = 'J';
            break;
        case QUEEN:
            rank_char = 'Q';
            break;
        case KING:
            rank_char = 'K';
            break;
        case ACE:
            rank_char = 'A';
            break;
    }
    printf("%c%c ", rank_char, suit_char);
}

// Function to print a hand of cards.
void print_hand(struct hand hand) {
    for (int i = 0; i < 5; i++) {
        print_card(hand.cards[i]);
    }
    printf("\n");
}

// Main function.
int main() {
    srand(time(NULL));

    // Generate a random hand of cards.
    struct hand hand = generate_hand();

    // Print the hand of cards.
    printf("Your hand: ");
    print_hand(hand);

    return 0;
}