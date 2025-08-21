//GEMINI-pro DATASET v1.0 Category: Poker Game ; Style: random
#include <stdio.h>
#include <time.h>
#include <stdlib.h>

#define NUM_CARDS 52
#define NUM_PLAYERS 4

typedef struct {
    int rank;
    int suit;
} card_t;

typedef struct {
    card_t cards[NUM_CARDS];
    int num_cards;
} deck_t;

typedef struct {
    card_t cards[NUM_CARDS];
    int num_cards;
} hand_t;

void print_card(card_t card) {
    char rank_name[] = "23456789TJQKA";
    char suit_name[] = "CDHS";
    printf("%c%c", rank_name[card.rank], suit_name[card.suit]);
}

void print_hand(hand_t hand) {
    for (int i = 0; i < hand.num_cards; i++) {
        print_card(hand.cards[i]);
        printf(" ");
    }
    printf("\n");
}

void create_deck(deck_t *deck) {
    for (int i = 0; i < NUM_CARDS; i++) {
        deck->cards[i].rank = i % 13;
        deck->cards[i].suit = i / 13;
    }
}

void shuffle_deck(deck_t *deck) {
    for (int i = 0; i < NUM_CARDS; i++) {
        int j = rand() % NUM_CARDS;
        card_t temp = deck->cards[i];
        deck->cards[i] = deck->cards[j];
        deck->cards[j] = temp;
    }
}

void deal_cards(deck_t *deck, hand_t *hands) {
    for (int i = 0; i < NUM_PLAYERS; i++) {
        for (int j = 0; j < NUM_CARDS / NUM_PLAYERS; j++) {
            hands[i].cards[j] = deck->cards[i * (NUM_CARDS / NUM_PLAYERS) + j];
            hands[i].num_cards++;
        }
    }
}

int compare_hands(hand_t hand1, hand_t hand2) {
    // Compare the highest-ranking cards first
    for (int i = 0; i < NUM_CARDS; i++) {
        if (hand1.cards[i].rank > hand2.cards[i].rank) {
            return 1;
        } else if (hand1.cards[i].rank < hand2.cards[i].rank) {
            return -1;
        }
    }

    // If the highest-ranking cards are the same, compare the second-highest-ranking cards, and so on
    for (int i = 1; i < NUM_CARDS; i++) {
        if (hand1.cards[i].rank > hand2.cards[i].rank) {
            return 1;
        } else if (hand1.cards[i].rank < hand2.cards[i].rank) {
            return -1;
        }
    }

    // If all of the cards are the same, then the hands are tied
    return 0;
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create the deck of cards
    deck_t deck;
    create_deck(&deck);

    // Shuffle the deck
    shuffle_deck(&deck);

    // Deal the cards to the players
    hand_t hands[NUM_PLAYERS];
    deal_cards(&deck, hands);

    // Print the players' hands
    for (int i = 0; i < NUM_PLAYERS; i++) {
        printf("Player %d: ", i + 1);
        print_hand(hands[i]);
    }

    // Compare the players' hands
    int winner = -1;
    for (int i = 0; i < NUM_PLAYERS; i++) {
        for (int j = i + 1; j < NUM_PLAYERS; j++) {
            int result = compare_hands(hands[i], hands[j]);
            if (result == 1) {
                winner = i;
            } else if (result == -1) {
                winner = j;
            }
        }
    }

    // Print the winner
    if (winner == -1) {
        printf("Tie!\n");
    } else {
        printf("Player %d wins!\n", winner + 1);
    }

    return 0;
}