//GEMINI-pro DATASET v1.0 Category: Poker Game ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define the card suits and values
#define SUIT_COUNT 4
#define SUITS "SHDC"
#define VALUE_COUNT 13
#define VALUES "23456789TJQKA"

// Define the poker hand rankings
#define HIGH_CARD 0
#define PAIR 1
#define TWO_PAIR 2
#define THREE_OF_A_KIND 3
#define STRAIGHT 4
#define FLUSH 5
#define FULL_HOUSE 6
#define FOUR_OF_A_KIND 7
#define STRAIGHT_FLUSH 8
#define ROYAL_FLUSH 9

// Define the maximum number of cards in a hand
#define HAND_SIZE 5

// Create a struct to represent a card
typedef struct {
    char suit;
    char value;
} Card;

// Create a struct to represent a hand of cards
typedef struct {
    Card cards[HAND_SIZE];
} Hand;

// Create a function to compare two cards
int compare_cards(const void *a, const void *b) {
    Card *card1 = (Card *)a;
    Card *card2 = (Card *)b;

    if (card1->value < card2->value) {
        return -1;
    } else if (card1->value > card2->value) {
        return 1;
    } else {
        return 0;
    }
}

// Create a function to determine the rank of a hand
int evaluate_hand(Hand *hand) {
    // Sort the hand in ascending order
    qsort(hand->cards, HAND_SIZE, sizeof(Card), compare_cards);

    // Check for a royal flush
    if (hand->cards[0].value == 'A' && hand->cards[1].value == 'K' && hand->cards[2].value == 'Q' && hand->cards[3].value == 'J' && hand->cards[4].value == '1' && hand->cards[0].suit == hand->cards[1].suit && hand->cards[1].suit == hand->cards[2].suit && hand->cards[2].suit == hand->cards[3].suit && hand->cards[3].suit == hand->cards[4].suit) {
        return ROYAL_FLUSH;
    }

    // Check for a straight flush
    if (hand->cards[0].value + 1 == hand->cards[1].value && hand->cards[1].value + 1 == hand->cards[2].value && hand->cards[2].value + 1 == hand->cards[3].value && hand->cards[3].value + 1 == hand->cards[4].value && hand->cards[0].suit == hand->cards[1].suit && hand->cards[1].suit == hand->cards[2].suit && hand->cards[2].suit == hand->cards[3].suit && hand->cards[3].suit == hand->cards[4].suit) {
        return STRAIGHT_FLUSH;
    }

    // Check for a four of a kind
    if (hand->cards[0].value == hand->cards[1].value && hand->cards[1].value == hand->cards[2].value && hand->cards[2].value == hand->cards[3].value) {
        return FOUR_OF_A_KIND;
    } else if (hand->cards[1].value == hand->cards[2].value && hand->cards[2].value == hand->cards[3].value && hand->cards[3].value == hand->cards[4].value) {
        return FOUR_OF_A_KIND;
    }

    // Check for a full house
    if (hand->cards[0].value == hand->cards[1].value && hand->cards[1].value == hand->cards[2].value && hand->cards[3].value == hand->cards[4].value) {
        return FULL_HOUSE;
    } else if (hand->cards[0].value == hand->cards[1].value && hand->cards[2].value == hand->cards[3].value && hand->cards[3].value == hand->cards[4].value) {
        return FULL_HOUSE;
    }

    // Check for a flush
    if (hand->cards[0].suit == hand->cards[1].suit && hand->cards[1].suit == hand->cards[2].suit && hand->cards[2].suit == hand->cards[3].suit && hand->cards[3].suit == hand->cards[4].suit) {
        return FLUSH;
    }

    // Check for a straight
    if (hand->cards[0].value + 1 == hand->cards[1].value && hand->cards[1].value + 1 == hand->cards[2].value && hand->cards[2].value + 1 == hand->cards[3].value && hand->cards[3].value + 1 == hand->cards[4].value) {
        return STRAIGHT;
    }

    // Check for a three of a kind
    if (hand->cards[0].value == hand->cards[1].value && hand->cards[1].value == hand->cards[2].value) {
        return THREE_OF_A_KIND;
    } else if (hand->cards[1].value == hand->cards[2].value && hand->cards[2].value == hand->cards[3].value) {
        return THREE_OF_A_KIND;
    } else if (hand->cards[2].value == hand->cards[3].value && hand->cards[3].value == hand->cards[4].value) {
        return THREE_OF_A_KIND;
    }

    // Check for two pair
    if (hand->cards[0].value == hand->cards[1].value && hand->cards[2].value == hand->cards[3].value) {
        return TWO_PAIR;
    } else if (hand->cards[0].value == hand->cards[1].value && hand->cards[3].value == hand->cards[4].value) {
        return TWO_PAIR;
    } else if (hand->cards[1].value == hand->cards[2].value && hand->cards[3].value == hand->cards[4].value) {
        return TWO_PAIR;
    }

    // Check for a pair
    if (hand->cards[0].value == hand->cards[1].value) {
        return PAIR;
    } else if (hand->cards[1].value == hand->cards[2].value) {
        return PAIR;
    } else if (hand->cards[2].value == hand->cards[3].value) {
        return PAIR;
    } else if (hand->cards[3].value == hand->cards[4].value) {
        return PAIR;
    }

    // Otherwise, it's a high card
    return HIGH_CARD;
}

// Create a function to print a hand
void print_hand(Hand *hand) {
    for (int i = 0; i < HAND_SIZE; i++) {
        printf("%c%c ", hand->cards[i].value, hand->cards[i].suit);
    }
    printf("\n");
}

// Create a function to generate a random hand
void generate_hand(Hand *hand) {
    for (int i = 0; i < HAND_SIZE; i++) {
        hand->cards[i].suit = SUITS[rand() % SUIT_COUNT];
        hand->cards[i].value = VALUES[rand() % VALUE_COUNT];
    }
}

// Create a function to play a game of poker
void play_poker() {
    // Create two hands
    Hand hand1, hand2;

    // Generate two random hands
    generate_hand(&hand1);
    generate_hand(&hand2);

    // Evaluate the two hands
    int hand1_rank = evaluate_hand(&hand1);
    int hand2_rank = evaluate_hand(&hand2);

    // Print the two hands
    printf("Hand 1: ");
    print_hand(&hand1);
    printf("Hand 2: ");
    print_hand(&hand2);

    // Determine the winner
    if (hand1_rank > hand2_rank) {
        printf("Hand 1 wins!\n");
    } else if (hand2_rank > hand1_rank) {
        printf("Hand 2 wins!\n");
    } else {
        printf("Tie!\n");
    }
}

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Play a game of poker
    play_poker();

    return 0;
}