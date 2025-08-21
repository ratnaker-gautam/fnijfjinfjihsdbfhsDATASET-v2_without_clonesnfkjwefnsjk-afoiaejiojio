//GEMINI-pro DATASET v1.0 Category: Poker Game ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_SUITS 4
#define NUM_RANKS 13
#define NUM_CARDS 52
#define NUM_PLAYERS 2

typedef struct card {
    int suit;
    int rank;
} card;

typedef struct hand {
    card cards[5];
    int num_cards;
} hand;

typedef struct player {
    hand hand;
    int chips;
} player;

typedef struct game {
    player players[NUM_PLAYERS];
    card deck[NUM_CARDS];
    int deck_index;
} game;

// Initializes the deck of cards
void init_deck(game *g) {
    int i, j;
    for (i = 0; i < NUM_SUITS; i++) {
        for (j = 0; j < NUM_RANKS; j++) {
            g->deck[i * NUM_RANKS + j].suit = i;
            g->deck[i * NUM_RANKS + j].rank = j;
        }
    }
}

// Shuffles the deck of cards
void shuffle_deck(game *g) {
    int i, j, k;
    for (i = 0; i < NUM_CARDS; i++) {
        j = rand() % NUM_CARDS;
        k = rand() % NUM_CARDS;
        card temp = g->deck[j];
        g->deck[j] = g->deck[k];
        g->deck[k] = temp;
    }
}

// Deals a hand of cards to a player
void deal_hand(game *g, player *p) {
    int i;
    for (i = 0; i < 5; i++) {
        p->hand.cards[i] = g->deck[g->deck_index++];
        p->hand.num_cards++;
    }
}

// Compares two hands and returns the winner
int compare_hands(hand *h1, hand *h2) {
    int i;
    for (i = 0; i < 5; i++) {
        if (h1->cards[i].rank > h2->cards[i].rank) {
            return 1;
        } else if (h1->cards[i].rank < h2->cards[i].rank) {
            return -1;
        }
    }
    return 0;
}

// Plays a game of poker
void play_game(game *g) {
    int i;
    // Deal hands to the players
    for (i = 0; i < NUM_PLAYERS; i++) {
        deal_hand(g, &g->players[i]);
    }

    // Compare hands and determine the winner
    int winner = compare_hands(&g->players[0].hand, &g->players[1].hand);
    if (winner == 1) {
        printf("Player 1 wins!\n");
    } else if (winner == -1) {
        printf("Player 2 wins!\n");
    } else {
        printf("Tie!\n");
    }
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create a new game
    game g;

    // Initialize the deck of cards
    init_deck(&g);

    // Shuffle the deck of cards
    shuffle_deck(&g);

    // Play the game
    play_game(&g);

    return 0;
}