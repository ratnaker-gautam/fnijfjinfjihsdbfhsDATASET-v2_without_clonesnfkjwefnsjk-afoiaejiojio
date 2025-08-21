//GEMINI-pro DATASET v1.0 Category: Poker Game ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DECK_SIZE 52
#define HAND_SIZE 5

typedef struct {
    char suit;
    int rank;
} Card;

typedef struct {
    Card cards[HAND_SIZE];
} Hand;

int compare_cards(const void *a, const void *b) {
    const Card *card_a = (const Card *)a;
    const Card *card_b = (const Card *)b;

    return card_a->rank - card_b->rank;
}

int evaluate_hand(Hand *hand) {
    // Sort the hand in ascending order of rank.
    qsort(hand->cards, HAND_SIZE, sizeof(Card), compare_cards);

    // Check for a royal flush.
    if (hand->cards[0].rank == 10 && hand->cards[1].rank == 11 && hand->cards[2].rank == 12 && hand->cards[3].rank == 13 && hand->cards[4].rank == 14 && hand->cards[0].suit == hand->cards[1].suit && hand->cards[1].suit == hand->cards[2].suit && hand->cards[2].suit == hand->cards[3].suit && hand->cards[3].suit == hand->cards[4].suit) {
        return 10;
    }

    // Check for a straight flush.
    else if (hand->cards[0].rank == hand->cards[1].rank - 1 && hand->cards[1].rank == hand->cards[2].rank - 1 && hand->cards[2].rank == hand->cards[3].rank - 1 && hand->cards[3].rank == hand->cards[4].rank - 1 && hand->cards[0].suit == hand->cards[1].suit && hand->cards[1].suit == hand->cards[2].suit && hand->cards[2].suit == hand->cards[3].suit && hand->cards[3].suit == hand->cards[4].suit) {
        return 9;
    }

    // Check for a four of a kind.
    else if (hand->cards[0].rank == hand->cards[1].rank && hand->cards[1].rank == hand->cards[2].rank && hand->cards[2].rank == hand->cards[3].rank) {
        return 8;
    }

    else if (hand->cards[1].rank == hand->cards[2].rank && hand->cards[2].rank == hand->cards[3].rank && hand->cards[3].rank == hand->cards[4].rank) {
        return 8;
    }

    // Check for a full house.
    else if (hand->cards[0].rank == hand->cards[1].rank && hand->cards[1].rank == hand->cards[2].rank && hand->cards[3].rank == hand->cards[4].rank) {
        return 7;
    }

    else if (hand->cards[0].rank == hand->cards[1].rank && hand->cards[2].rank == hand->cards[3].rank && hand->cards[3].rank == hand->cards[4].rank) {
        return 7;
    }

    // Check for a flush.
    else if (hand->cards[0].suit == hand->cards[1].suit && hand->cards[1].suit == hand->cards[2].suit && hand->cards[2].suit == hand->cards[3].suit && hand->cards[3].suit == hand->cards[4].suit) {
        return 6;
    }

    // Check for a straight.
    else if (hand->cards[0].rank == hand->cards[1].rank - 1 && hand->cards[1].rank == hand->cards[2].rank - 1 && hand->cards[2].rank == hand->cards[3].rank - 1 && hand->cards[3].rank == hand->cards[4].rank - 1) {
        return 5;
    }

    // Check for a three of a kind.
    else if (hand->cards[0].rank == hand->cards[1].rank && hand->cards[1].rank == hand->cards[2].rank) {
        return 4;
    }

    else if (hand->cards[1].rank == hand->cards[2].rank && hand->cards[2].rank == hand->cards[3].rank) {
        return 4;
    }

    else if (hand->cards[2].rank == hand->cards[3].rank && hand->cards[3].rank == hand->cards[4].rank) {
        return 4;
    }

    // Check for two pair.
    else if (hand->cards[0].rank == hand->cards[1].rank && hand->cards[2].rank == hand->cards[3].rank) {
        return 3;
    }

    else if (hand->cards[0].rank == hand->cards[1].rank && hand->cards[3].rank == hand->cards[4].rank) {
        return 3;
    }

    else if (hand->cards[1].rank == hand->cards[2].rank && hand->cards[3].rank == hand->cards[4].rank) {
        return 3;
    }

    // Check for one pair.
    else if (hand->cards[0].rank == hand->cards[1].rank) {
        return 2;
    }

    else if (hand->cards[1].rank == hand->cards[2].rank) {
        return 2;
    }

    else if (hand->cards[2].rank == hand->cards[3].rank) {
        return 2;
    }

    else if (hand->cards[3].rank == hand->cards[4].rank) {
        return 2;
    }

    // Otherwise, it's a high card.
    else {
        return 1;
    }
}

void print_hand(Hand *hand) {
    for (int i = 0; i < HAND_SIZE; i++) {
        printf("%c%d ", hand->cards[i].suit, hand->cards[i].rank);
    }

    printf("\n");
}

int main() {
    // Create a deck of cards.
    Card deck[DECK_SIZE];

    for (int i = 0; i < DECK_SIZE; i++) {
        deck[i].suit = (i / 13) + 1;
        deck[i].rank = (i % 13) + 1;
    }

    // Shuffle the deck.
    for (int i = 0; i < DECK_SIZE; i++) {
        int r = rand() % DECK_SIZE;

        Card temp = deck[i];
        deck[i] = deck[r];
        deck[r] = temp;
    }

    // Deal a hand to the player.
    Hand hand;

    for (int i = 0; i < HAND_SIZE; i++) {
        hand.cards[i] = deck[i];
    }

    // Evaluate the player's hand.
    int hand_value = evaluate_hand(&hand);

    // Print the player's hand and its value.
    printf("Your hand: ");
    print_hand(&hand);
    printf("Hand value: %d\n", hand_value);

    return 0;
}