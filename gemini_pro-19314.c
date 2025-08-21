//GEMINI-pro DATASET v1.0 Category: Poker Game ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define NUM_PLAYERS 4
#define NUM_CARDS 52
#define NUM_RANKS 13
#define NUM_SUITS 4

typedef enum {
    HEARTS,
    DIAMONDS,
    CLUBS,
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

typedef struct {
    int player_id;
    hand_t hand;
    int chips;
} player_t;

void shuffle_deck(deck_t *deck) {
    for (int i = 0; i < NUM_CARDS; i++) {
        int j = rand() % NUM_CARDS;
        card_t temp = deck->cards[i];
        deck->cards[i] = deck->cards[j];
        deck->cards[j] = temp;
    }
}

void deal_cards(deck_t *deck, player_t *players) {
    for (int i = 0; i < NUM_PLAYERS; i++) {
        for (int j = 0; j < NUM_CARDS; j++) {
            players[i].hand.cards[j] = deck->cards[j];
            deck->num_cards--;
            players[i].hand.num_cards++;
        }
    }
}

void print_hand(hand_t hand) {
    for (int i = 0; i < hand.num_cards; i++) {
        switch (hand.cards[i].rank) {
            case TWO:
                printf("Two of ");
                break;
            case THREE:
                printf("Three of ");
                break;
            case FOUR:
                printf("Four of ");
                break;
            case FIVE:
                printf("Five of ");
                break;
            case SIX:
                printf("Six of ");
                break;
            case SEVEN:
                printf("Seven of ");
                break;
            case EIGHT:
                printf("Eight of ");
                break;
            case NINE:
                printf("Nine of ");
                break;
            case TEN:
                printf("Ten of ");
                break;
            case JACK:
                printf("Jack of ");
                break;
            case QUEEN:
                printf("Queen of ");
                break;
            case KING:
                printf("King of ");
                break;
            case ACE:
                printf("Ace of ");
                break;
        }
        switch (hand.cards[i].suit) {
            case HEARTS:
                printf("Hearts\n");
                break;
            case DIAMONDS:
                printf("Diamonds\n");
                break;
            case CLUBS:
                printf("Clubs\n");
                break;
            case SPADES:
                printf("Spades\n");
                break;
        }
    }
}

int main() {
    srand(time(NULL));

    deck_t deck;
    for (int i = 0; i < NUM_CARDS; i++) {
        deck.cards[i].rank = i % NUM_RANKS;
        deck.cards[i].suit = i / NUM_RANKS;
    }
    deck.num_cards = NUM_CARDS;

    player_t players[NUM_PLAYERS];
    for (int i = 0; i < NUM_PLAYERS; i++) {
        players[i].player_id = i;
        players[i].hand.num_cards = 0;
        players[i].chips = 100;
    }

    shuffle_deck(&deck);
    deal_cards(&deck, players);

    for (int i = 0; i < NUM_PLAYERS; i++) {
        printf("Player %d's hand:\n", i);
        print_hand(players[i].hand);
    }

    return 0;
}