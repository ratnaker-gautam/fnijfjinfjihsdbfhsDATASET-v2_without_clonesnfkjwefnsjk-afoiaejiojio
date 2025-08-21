//Falcon-180B DATASET v1.0 Category: Poker Game ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARDS 52
#define NUM_PLAYERS 5
#define NUM_ROUNDS 3

typedef struct {
    char suit;
    int value;
} Card;

typedef struct {
    Card hand[7];
    int num_cards;
} Player;

void shuffle_deck(Card deck[NUM_CARDS]) {
    int i;
    for (i = 0; i < NUM_CARDS; i++) {
        int j = rand() % NUM_CARDS;
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void deal_card(Card deck[NUM_CARDS], Player *player) {
    Card card = deck[0];
    deck[0] = deck[--player->num_cards];
    player->hand[player->num_cards] = card;
}

int compare_cards(Card card1, Card card2) {
    if (card1.value > card2.value) {
        return 1;
    } else if (card1.value < card2.value) {
        return -1;
    } else {
        return 0;
    }
}

int main() {
    srand(time(NULL));
    Card deck[NUM_CARDS];
    shuffle_deck(deck);

    Player players[NUM_PLAYERS];
    int i;
    for (i = 0; i < NUM_PLAYERS; i++) {
        players[i].num_cards = 0;
    }

    int round = 0;
    while (round < NUM_ROUNDS) {
        printf("Round %d\n", round + 1);

        for (i = 0; i < NUM_PLAYERS; i++) {
            if (players[i].num_cards < 7) {
                deal_card(deck, &players[i]);
            }
        }

        int winner = 0;
        for (i = 1; i < NUM_PLAYERS; i++) {
            if (compare_cards(players[i].hand[0], players[0].hand[0]) > 0) {
                winner = i;
            }
        }

        printf("Winner: Player %d\n", winner + 1);
        round++;
    }

    return 0;
}