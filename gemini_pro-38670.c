//GEMINI-pro DATASET v1.0 Category: Poker Game ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>

#define NUM_CARDS 52
#define NUM_PLAYERS 4

typedef struct {
    int rank;
    int suit;
} card;

typedef struct {
    card cards[NUM_CARDS];
    int num_cards;
} deck;

typedef struct {
    card cards[NUM_PLAYERS][NUM_CARDS];
    int num_cards[NUM_PLAYERS];
} hand;

void print_card(card c) {
    char ranks[] = "23456789TJQKA";
    char suits[] = "CDHS";
    printf("%c%c", ranks[c.rank], suits[c.suit]);
}

void print_deck(deck d) {
    for (int i = 0; i < d.num_cards; i++) {
        print_card(d.cards[i]);
        printf(" ");
    }
    printf("\n");
}

void print_hand(hand h) {
    for (int i = 0; i < NUM_PLAYERS; i++) {
        printf("Player %d: ", i);
        for (int j = 0; j < h.num_cards[i]; j++) {
            print_card(h.cards[i][j]);
            printf(" ");
        }
        printf("\n");
    }
}

void shuffle_deck(deck *d) {
    for (int i = 0; i < d->num_cards; i++) {
        int j = rand() % d->num_cards;
        card tmp = d->cards[i];
        d->cards[i] = d->cards[j];
        d->cards[j] = tmp;
    }
}

void deal_cards(deck *d, hand *h) {
    for (int i = 0; i < NUM_PLAYERS; i++) {
        for (int j = 0; j < NUM_CARDS; j++) {
            h->cards[i][j] = d->cards[j];
            h->num_cards[i] = j + 1;
        }
        d->num_cards -= NUM_CARDS;
    }
}

int main() {
    deck d;
    hand h;
    for (int i = 0; i < NUM_CARDS; i++) {
        d.cards[i].rank = i % 13;
        d.cards[i].suit = i / 13;
    }
    d.num_cards = NUM_CARDS;
    shuffle_deck(&d);
    deal_cards(&d, &h);
    print_hand(h);
    return 0;
}