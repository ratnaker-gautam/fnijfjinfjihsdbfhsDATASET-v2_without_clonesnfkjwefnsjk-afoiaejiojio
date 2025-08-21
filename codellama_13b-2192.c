//Code Llama-13B DATASET v1.0 Category: Poker Game ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_PLAYERS 5
#define MAX_HAND_SIZE 5
#define MAX_SUITS 4
#define MAX_RANKS 13

typedef struct {
    int suit;
    int rank;
} Card;

void init_deck(Card deck[]) {
    for (int i = 0; i < NUM_PLAYERS; i++) {
        for (int j = 0; j < MAX_HAND_SIZE; j++) {
            deck[i * MAX_HAND_SIZE + j].suit = rand() % MAX_SUITS;
            deck[i * MAX_HAND_SIZE + j].rank = rand() % MAX_RANKS;
        }
    }
}

void shuffle_deck(Card deck[]) {
    for (int i = 0; i < NUM_PLAYERS; i++) {
        for (int j = 0; j < MAX_HAND_SIZE; j++) {
            int index = rand() % NUM_PLAYERS * MAX_HAND_SIZE + rand() % MAX_HAND_SIZE;
            Card temp = deck[i * MAX_HAND_SIZE + j];
            deck[i * MAX_HAND_SIZE + j] = deck[index];
            deck[index] = temp;
        }
    }
}

void print_hand(Card hand[]) {
    for (int i = 0; i < MAX_HAND_SIZE; i++) {
        printf("%c%c ", hand[i].suit + 97, hand[i].rank + 48);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    Card deck[NUM_PLAYERS * MAX_HAND_SIZE];
    init_deck(deck);
    shuffle_deck(deck);

    for (int i = 0; i < NUM_PLAYERS; i++) {
        Card hand[MAX_HAND_SIZE];
        for (int j = 0; j < MAX_HAND_SIZE; j++) {
            hand[j] = deck[i * MAX_HAND_SIZE + j];
        }
        print_hand(hand);
    }

    return 0;
}