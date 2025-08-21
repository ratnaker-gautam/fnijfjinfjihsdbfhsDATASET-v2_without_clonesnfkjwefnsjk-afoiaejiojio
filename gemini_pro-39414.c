//GEMINI-pro DATASET v1.0 Category: Recursive ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLAYERS 4
#define MAX_CARDS 52
#define MAX_HAND 13

typedef struct {
    int rank;
    int suit;
} card;

typedef struct {
    card hand[MAX_HAND];
    int num_cards;
} player;

typedef struct {
    card deck[MAX_CARDS];
    int num_cards;
} deck;

void shuffle(deck *d) {
    for (int i = 0; i < d->num_cards; i++) {
        int j = rand() % d->num_cards;
        card temp = d->deck[i];
        d->deck[i] = d->deck[j];
        d->deck[j] = temp;
    }
}

void deal(deck *d, player *p, int num_players) {
    for (int i = 0; i < num_players; i++) {
        for (int j = 0; j < MAX_HAND; j++) {
            p[i].hand[j] = d->deck[d->num_cards - 1];
            d->num_cards--;
        }
        p[i].num_cards = MAX_HAND;
    }
}

int compare(card c1, card c2) {
    if (c1.rank == c2.rank) {
        return c1.suit - c2.suit;
    } else {
        return c1.rank - c2.rank;
    }
}

int play_card(player *p, card c) {
    int i;
    for (i = 0; i < p->num_cards; i++) {
        if (compare(p->hand[i], c) == 0) {
            break;
        }
    }
    if (i == p->num_cards) {
        return -1;
    } else {
        for (int j = i; j < p->num_cards - 1; j++) {
            p->hand[j] = p->hand[j + 1];
        }
        p->num_cards--;
        return 0;
    }
}

int main() {
    srand(time(NULL));

    deck d;
    d.num_cards = MAX_CARDS;
    for (int i = 0; i < d.num_cards; i++) {
        d.deck[i].rank = (i % 13) + 1;
        d.deck[i].suit = (i / 13) + 1;
    }
    shuffle(&d);

    player p[MAX_PLAYERS];
    deal(&d, p, MAX_PLAYERS);

    card c;
    int turn = 0;
    while (d.num_cards > 0) {
        c = d.deck[d.num_cards - 1];
        d.num_cards--;
        printf("Card played: %d of %d\n", c.rank, c.suit);
        int played = play_card(&p[turn], c);
        if (played == -1) {
            printf("Player %d loses!\n", turn + 1);
            for (int i = 0; i < MAX_PLAYERS; i++) {
                if (i != turn) {
                    printf("Player %d has %d cards left\n", i + 1, p[i].num_cards);
                }
            }
            return 0;
        }
        turn = (turn + 1) % MAX_PLAYERS;
    }

    int winner = -1;
    int min_cards = MAX_HAND;
    for (int i = 0; i < MAX_PLAYERS; i++) {
        if (p[i].num_cards < min_cards) {
            min_cards = p[i].num_cards;
            winner = i;
        }
    }
    printf("Player %d wins!\n", winner + 1);
    return 0;
}