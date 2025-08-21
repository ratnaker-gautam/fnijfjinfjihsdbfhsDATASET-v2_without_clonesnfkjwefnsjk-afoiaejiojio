//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NUM_PLAYERS 4
#define NUM_CARDS 52

typedef struct {
    int value;
    char suit;
} Card;

typedef struct {
    Card cards[NUM_CARDS];
    int num_cards;
} Deck;

typedef struct {
    Card cards[NUM_CARDS];
    int num_cards;
} Hand;

typedef struct {
    int player_num;
    Hand hand;
} Player;

void create_deck(Deck *deck) {
    int i, j;
    int value;
    char suit;

    for (i = 0; i < NUM_CARDS; i++) {
        value = (i % 13) + 1;
        suit = "SHDC"[i / 13];
        deck->cards[i].value = value;
        deck->cards[i].suit = suit;
    }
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

void deal_cards(Deck *deck, Player *players) {
    int i, j;

    for (i = 0; i < NUM_PLAYERS; i++) {
        for (j = 0; j < NUM_CARDS / NUM_PLAYERS; j++) {
            players[i].hand.cards[j] = deck->cards[i * (NUM_CARDS / NUM_PLAYERS) + j];
            players[i].hand.num_cards++;
        }
    }
}

void print_hand(Hand *hand) {
    int i;

    for (i = 0; i < hand->num_cards; i++) {
        printf("%c%d ", hand->cards[i].suit, hand->cards[i].value);
    }
    printf("\n");
}

int main() {
    Deck deck;
    Player players[NUM_PLAYERS];
    int i;

    create_deck(&deck);
    shuffle_deck(&deck);
    deal_cards(&deck, players);

    for (i = 0; i < NUM_PLAYERS; i++) {
        printf("Player %d's hand: ", i + 1);
        print_hand(&players[i].hand);
    }

    return 0;
}