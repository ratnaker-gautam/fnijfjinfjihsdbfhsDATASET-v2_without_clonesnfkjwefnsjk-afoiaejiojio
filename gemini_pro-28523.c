//GEMINI-pro DATASET v1.0 Category: Memory Game ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARDS 52
#define NUM_PLAYERS 2

typedef struct {
    int rank;
    int suit;
} Card;

typedef struct {
    Card cards[NUM_CARDS];
    int num_cards;
} Deck;

typedef struct {
    Card cards[NUM_CARDS];
    int num_cards;
} Hand;

void initialize_deck(Deck *deck) {
    int i, j;

    for (i = 0; i < NUM_CARDS; i++) {
        deck->cards[i].rank = (i % 13) + 1;
        deck->cards[i].suit = (i / 13);
    }

    deck->num_cards = NUM_CARDS;
}

void shuffle_deck(Deck *deck) {
    int i, j;
    Card temp;

    for (i = 0; i < NUM_CARDS; i++) {
        j = rand() % NUM_CARDS;
        temp = deck->cards[i];
        deck->cards[i] = deck->cards[j];
        deck->cards[j] = temp;
    }
}

void deal_cards(Deck *deck, Hand *hands) {
    int i, j;

    for (i = 0; i < NUM_PLAYERS; i++) {
        for (j = 0; j < NUM_CARDS / NUM_PLAYERS; j++) {
            hands[i].cards[j] = deck->cards[i * (NUM_CARDS / NUM_PLAYERS) + j];
        }
        hands[i].num_cards = NUM_CARDS / NUM_PLAYERS;
    }

    deck->num_cards = 0;
}

void print_hand(Hand *hand) {
    int i;

    for (i = 0; i < hand->num_cards; i++) {
        printf("%d%s ", hand->cards[i].rank, hand->cards[i].suit == 0 ? "S" : (hand->cards[i].suit == 1 ? "H" : (hand->cards[i].suit == 2 ? "D" : "C")));
    }

    printf("\n");
}

int main() {
    Deck deck;
    Hand hands[NUM_PLAYERS];
    int i, j;

    srand(time(NULL));

    initialize_deck(&deck);
    shuffle_deck(&deck);
    deal_cards(&deck, hands);

    for (i = 0; i < NUM_PLAYERS; i++) {
        printf("Player %d's hand: ", i + 1);
        print_hand(&hands[i]);
    }

    return 0;
}