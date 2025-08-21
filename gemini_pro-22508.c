//GEMINI-pro DATASET v1.0 Category: Poker Game ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARDS 52
#define NUM_PLAYERS 4
#define NUM_RANKS 13
#define NUM_SUITS 4

typedef enum {
    CLUBS,
    DIAMONDS,
    HEARTS,
    SPADES
} suit_t;

typedef enum {
    TWO,
    THREE,
    FOUR,
    FIVE,
    SIX,
    SEVEN,
    EIGHT,
    NINE,
    TEN,
    JACK,
    QUEEN,
    KING,
    ACE
} rank_t;

typedef struct {
    rank_t rank;
    suit_t suit;
} card_t;

typedef struct {
    card_t cards[NUM_CARDS];
    int num_cards;
} deck_t;

typedef struct {
    card_t cards[NUM_CARDS];
    int num_cards;
} hand_t;

void shuffle_deck(deck_t *deck) {
    int i, j;
    card_t temp;

    for (i = 0; i < NUM_CARDS; i++) {
        j = rand() % NUM_CARDS;

        temp = deck->cards[i];
        deck->cards[i] = deck->cards[j];
        deck->cards[j] = temp;
    }
}

void deal_hand(deck_t *deck, hand_t *hand) {
    int i;

    for (i = 0; i < NUM_CARDS; i++) {
        hand->cards[i] = deck->cards[i];
        deck->num_cards--;
        hand->num_cards++;
    }
}

int compare_hands(hand_t *hand1, hand_t *hand2) {
    int i;

    for (i = 0; i < NUM_CARDS; i++) {
        if (hand1->cards[i].rank > hand2->cards[i].rank) {
            return 1;
        } else if (hand1->cards[i].rank < hand2->cards[i].rank) {
            return -1;
        }
    }

    return 0;
}

void print_hand(hand_t *hand) {
    int i;

    for (i = 0; i < NUM_CARDS; i++) {
        printf("%s of %s\n", hand->cards[i].rank, hand->cards[i].suit);
    }
}

int main() {
    deck_t deck;
    hand_t hand1, hand2;

    // Initialize the deck
    for (int i = 0; i < NUM_RANKS; i++) {
        for (int j = 0; j < NUM_SUITS; j++) {
            deck.cards[i * NUM_SUITS + j].rank = i;
            deck.cards[i * NUM_SUITS + j].suit = j;
        }
    }

    // Shuffle the deck
    shuffle_deck(&deck);

    // Deal the hands
    deal_hand(&deck, &hand1);
    deal_hand(&deck, &hand2);

    // Print the hands
    printf("Hand 1:\n");
    print_hand(&hand1);

    printf("Hand 2:\n");
    print_hand(&hand2);

    // Compare the hands
    int result = compare_hands(&hand1, &hand2);

    if (result == 1) {
        printf("Hand 1 wins!\n");
    } else if (result == -1) {
        printf("Hand 2 wins!\n");
    } else {
        printf("Tie!\n");
    }

    return 0;
}