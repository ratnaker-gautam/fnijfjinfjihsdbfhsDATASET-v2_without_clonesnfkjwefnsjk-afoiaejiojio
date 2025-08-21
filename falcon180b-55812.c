//Falcon-180B DATASET v1.0 Category: Poker Game ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct card {
    char suit;
    char rank;
} Card;

void init_deck(Card deck[]) {
    int i;
    for (i = 0; i < 52; i++) {
        deck[i].suit = 'h';
        deck[i].rank = '2' + i % 13;
    }
}

void shuffle_deck(Card deck[]) {
    int i, j;
    for (i = 0; i < 52; i++) {
        j = rand() % 52;
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void deal_card(Card deck[], Card hand[], int n) {
    hand[n] = deck[0];
    deck[0] = deck[51];
    deck[51] = hand[n];
}

int compare_cards(Card hand1[], Card hand2[]) {
    int i;
    for (i = 0; i < 5; i++) {
        if (hand1[i].rank > hand2[i].rank)
            return 1;
        else if (hand1[i].rank < hand2[i].rank)
            return -1;
    }
    return 0;
}

int main() {
    srand(time(0));
    Card deck[52];
    Card hand1[5], hand2[5];

    init_deck(deck);
    shuffle_deck(deck);

    deal_card(deck, hand1, 0);
    deal_card(deck, hand1, 1);
    deal_card(deck, hand1, 2);
    deal_card(deck, hand1, 3);
    deal_card(deck, hand1, 4);

    deal_card(deck, hand2, 0);
    deal_card(deck, hand2, 1);
    deal_card(deck, hand2, 2);
    deal_card(deck, hand2, 3);
    deal_card(deck, hand2, 4);

    int result = compare_cards(hand1, hand2);

    if (result == 1)
        printf("Player 1 wins!\n");
    else if (result == -1)
        printf("Player 2 wins!\n");
    else
        printf("It's a tie!\n");

    return 0;
}