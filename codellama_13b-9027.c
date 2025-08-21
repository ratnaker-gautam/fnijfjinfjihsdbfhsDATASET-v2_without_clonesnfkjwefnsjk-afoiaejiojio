//Code Llama-13B DATASET v1.0 Category: Poker Game ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARDS 52
#define NUM_PLAYERS 4

typedef struct {
    int value;
    char suit;
} Card;

typedef struct {
    Card cards[NUM_CARDS];
    int num_cards;
    int score;
} Hand;

void init_deck(Card deck[NUM_CARDS]) {
    int i, j;
    for (i = 0; i < NUM_CARDS; i++) {
        deck[i].value = i % 13;
        deck[i].suit = (i / 13) + 'A';
    }
}

void shuffle(Card deck[NUM_CARDS]) {
    int i, j, temp;
    for (i = 0; i < NUM_CARDS; i++) {
        j = rand() % NUM_CARDS;
        temp = deck[i].value;
        deck[i].value = deck[j].value;
        deck[j].value = temp;
    }
}

void deal_cards(Card deck[NUM_CARDS], Hand hands[NUM_PLAYERS]) {
    int i, j;
    for (i = 0; i < NUM_PLAYERS; i++) {
        for (j = 0; j < 5; j++) {
            hands[i].cards[j] = deck[j];
        }
    }
}

void print_hand(Hand hand) {
    int i;
    for (i = 0; i < hand.num_cards; i++) {
        printf("%c%d ", hand.cards[i].suit, hand.cards[i].value);
    }
    printf("\n");
}

int main() {
    Card deck[NUM_CARDS];
    Hand hands[NUM_PLAYERS];
    int i, j, k;

    srand(time(NULL));

    init_deck(deck);
    shuffle(deck);
    deal_cards(deck, hands);

    for (i = 0; i < NUM_PLAYERS; i++) {
        printf("Player %d: ", i + 1);
        print_hand(hands[i]);
    }

    return 0;
}