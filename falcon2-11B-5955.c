//Falcon2-11B DATASET v1.0 Category: Poker Game ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>

#define MAX_PLAYERS 4
#define MAX_CARDS 52

typedef struct {
    int rank;
    int suit;
} Card;

typedef struct {
    int player_id;
    Card hand[MAX_CARDS];
} Player;

void deal_cards(Player *players) {
    int i, j;
    Card cards[MAX_CARDS];
    for (i = 0; i < MAX_PLAYERS; i++) {
        for (j = 0; j < MAX_CARDS; j++) {
            cards[j] = (Card) {(i + 1) % 4, j % 13};
            players[i].hand[j] = cards[j];
        }
    }
}

int compare_cards(const void *a, const void *b) {
    const Card *c1 = (const Card *) a;
    const Card *c2 = (const Card *) b;
    if (c1->rank > c2->rank) {
        return 1;
    } else if (c1->rank < c2->rank) {
        return -1;
    } else {
        return 0;
    }
}

void print_hand(const Player *player) {
    int i;
    for (i = 0; i < 5; i++) {
        printf("Card %d: %d of %d\n", i + 1, player->hand[i].rank, player->hand[i].suit);
    }
}

int main() {
    Player players[MAX_PLAYERS];
    deal_cards(players);
    print_hand(players);
    return 0;
}