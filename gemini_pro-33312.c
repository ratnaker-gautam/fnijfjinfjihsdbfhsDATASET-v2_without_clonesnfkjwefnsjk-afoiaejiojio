//GEMINI-pro DATASET v1.0 Category: Poker Game ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DECK_SIZE 52
#define HAND_SIZE 5
#define NUM_PLAYERS 4

typedef enum {
    RANK_2,
    RANK_3,
    RANK_4,
    RANK_5,
    RANK_6,
    RANK_7,
    RANK_8,
    RANK_9,
    RANK_10,
    RANK_JACK,
    RANK_QUEEN,
    RANK_KING,
    RANK_ACE,
    NUM_RANKS
} Rank;

typedef enum {
    SUIT_CLUBS,
    SUIT_DIAMONDS,
    SUIT_HEARTS,
    SUIT_SPADES,
    NUM_SUITS
} Suit;

typedef struct {
    Rank rank;
    Suit suit;
} Card;

typedef struct {
    Card cards[HAND_SIZE];
} Hand;

typedef struct {
    Hand hands[NUM_PLAYERS];
} Game;

void create_deck(Card deck[]) {
    int i, j;
    for (i = 0; i < NUM_RANKS; i++) {
        for (j = 0; j < NUM_SUITS; j++) {
            deck[i * NUM_SUITS + j].rank = i;
            deck[i * NUM_SUITS + j].suit = j;
        }
    }
}

void shuffle_deck(Card deck[]) {
    int i, j;
    Card temp;
    for (i = 0; i < DECK_SIZE; i++) {
        j = rand() % DECK_SIZE;
        temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void deal_hands(Game *game, Card deck[]) {
    int i, j, k;
    for (i = 0; i < NUM_PLAYERS; i++) {
        for (j = 0; j < HAND_SIZE; j++) {
            game->hands[i].cards[j] = deck[i * HAND_SIZE + j];
        }
    }
}

void print_hand(Hand hand) {
    int i;
    for (i = 0; i < HAND_SIZE; i++) {
        printf("%c%c ", hand.cards[i].rank + '2', hand.cards[i].suit + 'C');
    }
    printf("\n");
}

int main() {
    Card deck[DECK_SIZE];
    Game game;

    create_deck(deck);
    shuffle_deck(deck);
    deal_hands(&game, deck);

    for (int i = 0; i < NUM_PLAYERS; i++) {
        printf("Player %d: ", i + 1);
        print_hand(game.hands[i]);
    }

    return 0;
}