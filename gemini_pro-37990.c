//GEMINI-pro DATASET v1.0 Category: Poker Game ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_PLAYERS 4
#define NUM_CARDS 5
#define NUM_DECKS 1

typedef struct card {
    int suit;
    int rank;
} card;

typedef struct player {
    card hand[NUM_CARDS];
    int score;
} player;

typedef struct game {
    card deck[NUM_DECKS * 52];
    int deck_size;
    player players[NUM_PLAYERS];
} game;

void shuffle_deck(game *g) {
    int i, j, k;
    for (i = 0; i < NUM_DECKS * 52; i++) {
        g->deck[i].suit = rand() % 4;
        g->deck[i].rank = rand() % 13;
    }
    for (i = 0; i < NUM_DECKS * 52; i++) {
        j = rand() % (NUM_DECKS * 52);
        k = rand() % (NUM_DECKS * 52);
        card temp = g->deck[j];
        g->deck[j] = g->deck[k];
        g->deck[k] = temp;
    }
    g->deck_size = NUM_DECKS * 52;
}

void deal_cards(game *g) {
    int i, j;
    for (i = 0; i < NUM_PLAYERS; i++) {
        for (j = 0; j < NUM_CARDS; j++) {
            g->players[i].hand[j] = g->deck[g->deck_size - 1];
            g->deck_size--;
        }
    }
}

int compare_hands(player *p1, player *p2) {
    int i, j;
    int p1_score = 0;
    int p2_score = 0;
    for (i = 0; i < NUM_CARDS; i++) {
        for (j = 0; j < NUM_CARDS; j++) {
            if (p1->hand[i].rank == p2->hand[j].rank) {
                p1_score++;
            }
            if (p2->hand[i].rank == p1->hand[j].rank) {
                p2_score++;
            }
        }
    }
    if (p1_score > p2_score) {
        return 1;
    } else if (p1_score == p2_score) {
        return 0;
    } else {
        return -1;
    }
}

void print_hand(player *p) {
    int i;
    for (i = 0; i < NUM_CARDS; i++) {
        printf("%s of %s\n", p->hand[i].rank, p->hand[i].suit);
    }
}

int main() {
    srand(time(NULL));
    game g;
    shuffle_deck(&g);
    deal_cards(&g);
    int i;
    for (i = 0; i < NUM_PLAYERS; i++) {
        print_hand(&g.players[i]);
    }
    int winner = -1;
    int max_score = 0;
    for (i = 0; i < NUM_PLAYERS; i++) {
        int score = 0;
        int j;
        for (j = 0; j < NUM_CARDS; j++) {
            score += g.players[i].hand[j].rank;
        }
        if (score > max_score) {
            max_score = score;
            winner = i;
        }
    }
    printf("Player %d wins with a score of %d\n", winner, max_score);
    return 0;
}