//GEMINI-pro DATASET v1.0 Category: Sorting ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLAYERS 4
#define MAX_CARDS 52

typedef struct {
    int value;
    char suit;
} Card;

typedef struct {
    int num_cards;
    Card cards[MAX_CARDS];
} Hand;

typedef struct {
    char name[20];
    Hand hand;
} Player;

void shuffle_deck(Card deck[]) {
    int i, j;
    Card temp;
    for (i = 0; i < MAX_CARDS; i++) {
        j = rand() % MAX_CARDS;
        temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void deal_cards(Player players[], Card deck[]) {
    int i, j;
    for (i = 0; i < MAX_CARDS; i++) {
        for (j = 0; j < MAX_PLAYERS; j++) {
            players[j].hand.cards[i] = deck[i];
            players[j].hand.num_cards++;
        }
    }
}

void sort_hand(Hand *hand) {
    int i, j;
    Card temp;
    for (i = 0; i < hand->num_cards; i++) {
        for (j = i + 1; j < hand->num_cards; j++) {
            if (hand->cards[i].value > hand->cards[j].value) {
                temp = hand->cards[i];
                hand->cards[i] = hand->cards[j];
                hand->cards[j] = temp;
            }
        }
    }
}

void print_hand(Hand *hand) {
    int i;
    for (i = 0; i < hand->num_cards; i++) {
        printf("%d%c ", hand->cards[i].value, hand->cards[i].suit);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    Card deck[MAX_CARDS];
    Player players[MAX_PLAYERS];

    int i;
    for (i = 0; i < MAX_CARDS; i++) {
        deck[i].value = (i % 13) + 1;
        deck[i].suit = "CDHS"[i / 13];
    }

    shuffle_deck(deck);
    deal_cards(players, deck);

    for (i = 0; i < MAX_PLAYERS; i++) {
        printf("%s's hand: ", players[i].name);
        sort_hand(&(players[i].hand));
        print_hand(&(players[i].hand));
    }

    return 0;
}