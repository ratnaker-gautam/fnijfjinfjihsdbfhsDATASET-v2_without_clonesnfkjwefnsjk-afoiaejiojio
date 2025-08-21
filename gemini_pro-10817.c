//GEMINI-pro DATASET v1.0 Category: Poker Game ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_RANKS 13
#define NUM_SUITS 4
#define NUM_CARDS 52
#define HAND_SIZE 5

typedef struct card {
    int rank;
    int suit;
} card;

typedef struct hand {
    card cards[HAND_SIZE];
} hand;

void print_card(card c) {
    char ranks[] = {'2', '3', '4', '5', '6', '7', '8', '9', 'T', 'J', 'Q', 'K', 'A'};
    char suits[] = {'C', 'D', 'H', 'S'};
    printf("%c%c ", ranks[c.rank], suits[c.suit]);
}

void print_hand(hand h) {
    for (int i = 0; i < HAND_SIZE; i++) {
        print_card(h.cards[i]);
    }
    printf("\n");
}

int compare_cards(card c1, card c2) {
    if (c1.rank == c2.rank) {
        return 0;
    } else if (c1.rank > c2.rank) {
        return 1;
    } else {
        return -1;
    }
}

int compare_hands(hand h1, hand h2) {
    int result = 0;
    for (int i = 0; i < HAND_SIZE; i++) {
        result = compare_cards(h1.cards[i], h2.cards[i]);
        if (result != 0) {
            return result;
        }
    }
    return result;
}

void sort_hand(hand *h) {
    for (int i = 0; i < HAND_SIZE; i++) {
        for (int j = i + 1; j < HAND_SIZE; j++) {
            if (compare_cards(h->cards[i], h->cards[j]) > 0) {
                card temp = h->cards[i];
                h->cards[i] = h->cards[j];
                h->cards[j] = temp;
            }
        }
    }
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create a deck of cards
    card deck[NUM_CARDS];
    for (int i = 0; i < NUM_RANKS; i++) {
        for (int j = 0; j < NUM_SUITS; j++) {
            deck[i * NUM_SUITS + j].rank = i;
            deck[i * NUM_SUITS + j].suit = j;
        }
    }

    // Shuffle the deck
    for (int i = 0; i < NUM_CARDS; i++) {
        int r = rand() % NUM_CARDS;
        card temp = deck[i];
        deck[i] = deck[r];
        deck[r] = temp;
    }

    // Deal a hand to each player
    hand player1_hand;
    hand player2_hand;
    for (int i = 0; i < HAND_SIZE; i++) {
        player1_hand.cards[i] = deck[i];
        player2_hand.cards[i] = deck[i + HAND_SIZE];
    }

    // Sort the hands
    sort_hand(&player1_hand);
    sort_hand(&player2_hand);

    // Print the hands
    printf("Player 1's hand: ");
    print_hand(player1_hand);
    printf("Player 2's hand: ");
    print_hand(player2_hand);

    // Compare the hands
    int result = compare_hands(player1_hand, player2_hand);
    if (result == 0) {
        printf("Tie!");
    } else if (result > 0) {
        printf("Player 1 wins!");
    } else {
        printf("Player 2 wins!");
    }

    return 0;
}