//GEMINI-pro DATASET v1.0 Category: Poker Game ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DECK_SIZE 52
#define HAND_SIZE 5

typedef struct {
    int rank;
    int suit;
} Card;

typedef struct {
    Card cards[HAND_SIZE];
} Hand;

void print_card(Card card) {
    char *ranks[] = {"Ace", "Two", "Three", "Four", "Five", "Six", "Seven", "Eight", "Nine", "Ten", "Jack", "Queen", "King"};
    char *suits[] = {"Hearts", "Diamonds", "Clubs", "Spades"};
    printf("%s of %s\n", ranks[card.rank], suits[card.suit]);
}

void print_hand(Hand hand) {
    for (int i = 0; i < HAND_SIZE; i++) {
        print_card(hand.cards[i]);
    }
}

int compare_hands(Hand hand1, Hand hand2) {
    int hand1_score = 0;
    int hand2_score = 0;

    // Calculate the score for each hand
    for (int i = 0; i < HAND_SIZE; i++) {
        hand1_score += hand1.cards[i].rank;
        hand2_score += hand2.cards[i].rank;
    }

    // Compare the scores
    if (hand1_score > hand2_score) {
        return 1;
    } else if (hand1_score < hand2_score) {
        return -1;
    } else {
        return 0;
    }
}

int main() {
    // Create a deck of cards
    Card deck[DECK_SIZE];
    for (int i = 0; i < DECK_SIZE; i++) {
        deck[i].rank = i % 13;
        deck[i].suit = i / 13;
    }

    // Shuffle the deck
    for (int i = 0; i < DECK_SIZE; i++) {
        int r = rand() % DECK_SIZE;
        Card temp = deck[i];
        deck[i] = deck[r];
        deck[r] = temp;
    }

    // Deal two hands
    Hand hand1;
    Hand hand2;
    for (int i = 0; i < HAND_SIZE; i++) {
        hand1.cards[i] = deck[i];
        hand2.cards[i] = deck[i + HAND_SIZE];
    }

    // Print the hands
    printf("Hand 1:\n");
    print_hand(hand1);
    printf("\nHand 2:\n");
    print_hand(hand2);

    // Compare the hands
    int result = compare_hands(hand1, hand2);
    if (result == 1) {
        printf("\nHand 1 wins!\n");
    } else if (result == -1) {
        printf("\nHand 2 wins!\n");
    } else {
        printf("\nIt's a tie!\n");
    }

    return 0;
}