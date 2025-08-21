//GEMINI-pro DATASET v1.0 Category: Poker Game ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DECK_SIZE 52
#define HAND_SIZE 5
#define NUM_PLAYERS 4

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
    card_t cards[HAND_SIZE];
} hand_t;

typedef struct {
    hand_t hand;
    int chips;
} player_t;

void print_card(card_t card) {
    const char *suit_names[] = {"Clubs", "Diamonds", "Hearts", "Spades"};
    const char *rank_names[] = {"Two", "Three", "Four", "Five", "Six", "Seven", "Eight", "Nine", "Ten", "Jack", "Queen", "King", "Ace"};

    printf("%s of %s", rank_names[card.rank], suit_names[card.suit]);
}

void print_hand(hand_t hand) {
    int i;

    for (i = 0; i < HAND_SIZE; i++) {
        print_card(hand.cards[i]);
        printf(" ");
    }

    printf("\n");
}

void print_player(player_t player) {
    printf("Player has %d chips and the following hand:\n", player.chips);
    print_hand(player.hand);
}

void shuffle_deck(card_t deck[]) {
    int i;

    for (i = 0; i < DECK_SIZE; i++) {
        int r = rand() % DECK_SIZE;
        card_t temp = deck[i];
        deck[i] = deck[r];
        deck[r] = temp;
    }
}

void deal_hands(card_t deck[], player_t players[]) {
    int i, j;

    for (i = 0; i < NUM_PLAYERS; i++) {
        for (j = 0; j < HAND_SIZE; j++) {
            players[i].hand.cards[j] = deck[i * HAND_SIZE + j];
        }
    }
}

int compare_hands(hand_t hand1, hand_t hand2) {
    int i;

    for (i = 0; i < HAND_SIZE; i++) {
        if (hand1.cards[i].rank > hand2.cards[i].rank) {
            return 1;
        } else if (hand1.cards[i].rank < hand2.cards[i].rank) {
            return -1;
        }
    }

    return 0;
}

int main() {
    card_t deck[DECK_SIZE];
    player_t players[NUM_PLAYERS];
    int i;

    srand(time(NULL));

    for (i = 0; i < DECK_SIZE; i++) {
        deck[i].suit = i / 13;
        deck[i].rank = i % 13;
    }

    shuffle_deck(deck);

    deal_hands(deck, players);

    for (i = 0; i < NUM_PLAYERS; i++) {
        print_player(players[i]);
    }

    int winner = -1;
    hand_t winning_hand;

    for (i = 0; i < NUM_PLAYERS; i++) {
        if (winner == -1 || compare_hands(players[i].hand, winning_hand) > 0) {
            winner = i;
            winning_hand = players[i].hand;
        }
    }

    printf("Player %d wins with the following hand:\n", winner + 1);
    print_hand(winning_hand);

    return 0;
}