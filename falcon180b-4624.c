//Falcon-180B DATASET v1.0 Category: Poker Game ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DECK_SIZE 52
#define NUM_PLAYERS 2
#define NUM_CARDS 5

typedef struct {
    char *name;
    int hand[NUM_CARDS];
} player_t;

void shuffle_deck(int deck[DECK_SIZE]) {
    srand(time(NULL));
    for (int i = 0; i < DECK_SIZE; i++) {
        int j = rand() % DECK_SIZE;
        int temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

int deal_card(int deck[DECK_SIZE]) {
    int card = deck[0];
    for (int i = 0; i < DECK_SIZE - 1; i++) {
        deck[i] = deck[i + 1];
    }
    return card;
}

int compare_hands(int hand1[NUM_CARDS], int hand2[NUM_CARDS]) {
    for (int i = 0; i < NUM_CARDS; i++) {
        if (hand1[i] > hand2[i]) {
            return 1;
        } else if (hand1[i] < hand2[i]) {
            return -1;
        }
    }
    return 0;
}

int main() {
    int deck[DECK_SIZE] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14};
    for (int i = 0; i < DECK_SIZE - 13; i++) {
        deck[i + 13] = deck[i] + 1;
    }
    shuffle_deck(deck);

    player_t players[NUM_PLAYERS] = {{.name = "Player 1",.hand = {0}}, {.name = "Player 2",.hand = {0}}};

    for (int i = 0; i < NUM_CARDS; i++) {
        int card = deal_card(deck);
        players[0].hand[i] = card;
        players[1].hand[i] = card;
    }

    printf("Player 1's hand: ");
    for (int i = 0; i < NUM_CARDS; i++) {
        printf("%d ", players[0].hand[i]);
    }
    printf("\n");

    printf("Player 2's hand: ");
    for (int i = 0; i < NUM_CARDS; i++) {
        printf("%d ", players[1].hand[i]);
    }
    printf("\n");

    int winner = 0;
    for (int i = 0; i < NUM_CARDS; i++) {
        if (players[0].hand[i] > players[1].hand[i]) {
            winner = 0;
        } else if (players[0].hand[i] < players[1].hand[i]) {
            winner = 1;
        }
    }

    if (winner == 0) {
        printf("Player 1 wins!\n");
    } else {
        printf("Player 2 wins!\n");
    }

    return 0;
}