//GEMINI-pro DATASET v1.0 Category: Poker Game ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NUM_CARDS 52
#define NUM_SUITS 4
#define NUM_RANKS 13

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
    suit_t suit;
    rank_t rank;
} card_t;

typedef struct {
    card_t cards[5];
} hand_t;

void print_card(card_t card) {
    char *suits[] = {"Clubs", "Diamonds", "Hearts", "Spades"};
    char *ranks[] = {"Two", "Three", "Four", "Five", "Six", "Seven", "Eight", "Nine", "Ten", "Jack", "Queen", "King", "Ace"};

    printf("%s of %s", ranks[card.rank], suits[card.suit]);
}

void print_hand(hand_t hand) {
    for (int i = 0; i < 5; i++) {
        print_card(hand.cards[i]);
        printf(" ");
    }
    printf("\n");
}

int compare_cards(card_t card1, card_t card2) {
    if (card1.rank > card2.rank) {
        return 1;
    } else if (card1.rank < card2.rank) {
        return -1;
    } else {
        return 0;
    }
}

int compare_hands(hand_t hand1, hand_t hand2) {
    for (int i = 0; i < 5; i++) {
        int result = compare_cards(hand1.cards[i], hand2.cards[i]);
        if (result != 0) {
            return result;
        }
    }

    return 0;
}

int main() {
    // Create a deck of cards.
    card_t deck[NUM_CARDS];
    for (int i = 0; i < NUM_SUITS; i++) {
        for (int j = 0; j < NUM_RANKS; j++) {
            deck[i * NUM_RANKS + j].suit = i;
            deck[i * NUM_RANKS + j].rank = j;
        }
    }

    // Shuffle the deck.
    for (int i = 0; i < NUM_CARDS; i++) {
        int r = rand() % (NUM_CARDS - i);
        card_t temp = deck[i];
        deck[i] = deck[r];
        deck[r] = temp;
    }

    // Deal two hands of five cards each.
    hand_t hand1;
    hand_t hand2;
    for (int i = 0; i < 5; i++) {
        hand1.cards[i] = deck[i];
        hand2.cards[i] = deck[i + 5];
    }

    // Print the hands.
    printf("Hand 1: ");
    print_hand(hand1);
    printf("Hand 2: ");
    print_hand(hand2);

    // Compare the hands.
    int result = compare_hands(hand1, hand2);
    if (result > 0) {
        printf("Hand 1 wins!\n");
    } else if (result < 0) {
        printf("Hand 2 wins!\n");
    } else {
        printf("Tie!\n");
    }

    return 0;
}