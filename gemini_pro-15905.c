//GEMINI-pro DATASET v1.0 Category: Poker Game ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_RANKS 13
#define NUM_SUITS 4
#define NUM_CARDS 52

typedef struct {
    int rank;
    int suit;
} Card;

typedef struct {
    Card cards[NUM_CARDS];
    int num_cards;
} Deck;

typedef struct {
    Card hand[5];
    int num_cards;
} Hand;

void init_deck(Deck *deck) {
    int i, j;
    for (i = 0; i < NUM_RANKS; i++) {
        for (j = 0; j < NUM_SUITS; j++) {
            deck->cards[i * NUM_SUITS + j].rank = i;
            deck->cards[i * NUM_SUITS + j].suit = j;
        }
    }
    deck->num_cards = NUM_CARDS;
}

void shuffle_deck(Deck *deck) {
    int i, j, k;
    Card temp;
    for (i = 0; i < deck->num_cards; i++) {
        j = rand() % deck->num_cards;
        k = rand() % deck->num_cards;
        temp = deck->cards[j];
        deck->cards[j] = deck->cards[k];
        deck->cards[k] = temp;
    }
}

void deal_hand(Deck *deck, Hand *hand) {
    int i;
    for (i = 0; i < hand->num_cards; i++) {
        hand->hand[i] = deck->cards[deck->num_cards - 1];
        deck->num_cards--;
    }
}

int compare_hands(Hand *hand1, Hand *hand2) {
    int i;
    for (i = 0; i < hand1->num_cards; i++) {
        if (hand1->hand[i].rank > hand2->hand[i].rank) {
            return 1;
        } else if (hand1->hand[i].rank < hand2->hand[i].rank) {
            return -1;
        }
    }
    return 0;
}

int main() {
    Deck deck;
    Hand hand1, hand2;
    int winner;

    srand(time(NULL));

    init_deck(&deck);
    shuffle_deck(&deck);
    deal_hand(&deck, &hand1);
    deal_hand(&deck, &hand2);

    winner = compare_hands(&hand1, &hand2);

    if (winner == 1) {
        printf("Hand 1 wins.\n");
    } else if (winner == -1) {
        printf("Hand 2 wins.\n");
    } else {
        printf("Tie.\n");
    }

    return 0;
}