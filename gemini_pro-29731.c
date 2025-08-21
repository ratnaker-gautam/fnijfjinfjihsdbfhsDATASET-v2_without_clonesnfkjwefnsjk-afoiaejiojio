//GEMINI-pro DATASET v1.0 Category: Memory Game ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PAIRS 10
#define MAX_CARDS 20

typedef struct {
    int id;
    char *image;
} Card;

typedef struct {
    Card *cards[MAX_PAIRS];
    int num_pairs;
} Deck;

typedef struct {
    Card *cards[MAX_CARDS];
    int num_cards;
} Hand;

void print_deck(Deck *deck) {
    for (int i = 0; i < deck->num_pairs; i++) {
        printf("%d: %s\n", deck->cards[i]->id, deck->cards[i]->image);
    }
}

void print_hand(Hand *hand) {
    for (int i = 0; i < hand->num_cards; i++) {
        printf("%d: %s\n", hand->cards[i]->id, hand->cards[i]->image);
    }
}

void create_deck(Deck *deck) {
    // Create a deck of cards
    for (int i = 0; i < MAX_PAIRS; i++) {
        deck->cards[i] = malloc(sizeof(Card));
        deck->cards[i]->id = i;
        deck->cards[i]->image = malloc(10);
        sprintf(deck->cards[i]->image, "Image %d", i);
    }
    deck->num_pairs = MAX_PAIRS;
}

void create_hand(Hand *hand, Deck *deck) {
    // Create a hand of cards
    for (int i = 0; i < MAX_CARDS; i++) {
        hand->cards[i] = malloc(sizeof(Card));
        hand->cards[i]->id = i;
        hand->cards[i]->image = malloc(10);
        int random_pair = rand() % deck->num_pairs;
        strcpy(hand->cards[i]->image, deck->cards[random_pair]->image);
    }
    hand->num_cards = MAX_CARDS;
}

int main(void) {
    // Initialize the random number generator
    srand(time(NULL));

    // Create a deck of cards
    Deck deck;
    create_deck(&deck);

    // Create a hand of cards
    Hand hand;
    create_hand(&hand, &deck);

    // Print the deck of cards
    print_deck(&deck);

    // Print the hand of cards
    print_hand(&hand);

    // Free the memory allocated for the deck of cards
    for (int i = 0; i < deck.num_pairs; i++) {
        free(deck.cards[i]->image);
        free(deck.cards[i]);
    }

    // Free the memory allocated for the hand of cards
    for (int i = 0; i < hand.num_cards; i++) {
        free(hand.cards[i]->image);
        free(hand.cards[i]);
    }

    return 0;
}