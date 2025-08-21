//GEMINI-pro DATASET v1.0 Category: Poker Game ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Card suits and ranks
char suits[] = {'H', 'S', 'C', 'D'};
char ranks[] = {'2', '3', '4', '5', '6', '7', '8', '9', 'T', 'J', 'Q', 'K', 'A'};

// Card structure
typedef struct card {
    char suit;
    char rank;
} card;

// Deck of cards
card deck[52];

// Initialize the deck
void init_deck() {
    int i, j;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 13; j++) {
            deck[i * 13 + j].suit = suits[i];
            deck[i * 13 + j].rank = ranks[j];
        }
    }
}

// Shuffle the deck
void shuffle_deck() {
    int i, j;
    card temp;
    for (i = 0; i < 52; i++) {
        j = rand() % 52;
        temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

// Deal a hand of 5 cards
card *deal_hand() {
    card *hand = malloc(sizeof(card) * 5);
    int i;
    for (i = 0; i < 5; i++) {
        hand[i] = deck[i];
    }
    return hand;
}

// Evaluate a hand
int evaluate_hand(card *hand) {
    int i, j;
    int ranks[13] = {0};
    int suits[4] = {0};
    int pairs = 0;
    int trips = 0;
    int quads = 0;
    int straight = 0;
    int flush = 0;
    int royal_flush = 0;

    // Count the number of each rank and suit
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 13; j++) {
            if (hand[i].rank == ranks[j]) {
                ranks[j]++;
            }
        }
        for (j = 0; j < 4; j++) {
            if (hand[i].suit == suits[j]) {
                suits[j]++;
            }
        }
    }

    // Check for pairs, trips, quads
    for (i = 0; i < 13; i++) {
        if (ranks[i] == 2) {
            pairs++;
        } else if (ranks[i] == 3) {
            trips++;
        } else if (ranks[i] == 4) {
            quads++;
        }
    }

    // Check for a straight
    for (i = 0; i < 13; i++) {
        if (ranks[i] > 0 && ranks[i + 1] > 0 && ranks[i + 2] > 0 && ranks[i + 3] > 0 && ranks[i + 4] > 0) {
            straight = 1;
        }
    }

    // Check for a flush
    for (i = 0; i < 4; i++) {
        if (suits[i] == 5) {
            flush = 1;
        }
    }

    // Check for a royal flush
    if (straight && flush && ranks[12] > 0) {
        royal_flush = 1;
    }

    // Return the hand value
    if (royal_flush) {
        return 10;
    } else if (straight && flush) {
        return 9;
    } else if (quads) {
        return 8;
    } else if (trips && pairs) {
        return 7;
    } else if (flush) {
        return 6;
    } else if (straight) {
        return 5;
    } else if (trips) {
        return 4;
    } else if (pairs) {
        return 3;
    } else {
        return 2;
    }
}

// Compare two hands
int compare_hands(card *hand1, card *hand2) {
    int hand1_value = evaluate_hand(hand1);
    int hand2_value = evaluate_hand(hand2);

    if (hand1_value > hand2_value) {
        return 1;
    } else if (hand1_value == hand2_value) {
        return 0;
    } else {
        return -1;
    }
}

// Play a game of poker
void play_poker() {
    // Initialize the deck and shuffle it
    init_deck();
    shuffle_deck();

    // Deal hands to the players
    card *hand1 = deal_hand();
    card *hand2 = deal_hand();

    // Evaluate the hands
    int hand1_value = evaluate_hand(hand1);
    int hand2_value = evaluate_hand(hand2);

    // Compare the hands
    int result = compare_hands(hand1, hand2);

    // Print the results
    printf("Hand 1: ");
    for (int i = 0; i < 5; i++) {
        printf("%c%c ", hand1[i].rank, hand1[i].suit);
    }
    printf("\n");

    printf("Hand 2: ");
    for (int i = 0; i < 5; i++) {
        printf("%c%c ", hand2[i].rank, hand2[i].suit);
    }
    printf("\n");

    if (result == 1) {
        printf("Hand 1 wins!\n");
    } else if (result == 0) {
        printf("Tie!\n");
    } else {
        printf("Hand 2 wins!\n");
    }

    // Free the memory allocated for the hands
    free(hand1);
    free(hand2);
}

int main() {
    srand(time(NULL));

    // Play a game of poker
    play_poker();

    return 0;
}