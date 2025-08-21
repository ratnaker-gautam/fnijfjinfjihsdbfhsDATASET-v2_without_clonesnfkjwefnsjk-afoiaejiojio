//Falcon-180B DATASET v1.0 Category: Poker Game ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct card {
    char suit;
    char rank;
} Card;

void shuffle(Card deck[], int n) {
    int i, j;
    for (i = 0; i < n; i++) {
        j = rand() % n;
        Card temp = deck[i];
        deck[i] = deck[j];
        deck[j] = temp;
    }
}

void deal(Card deck[], int n, int num_cards) {
    int i;
    for (i = 0; i < num_cards; i++) {
        printf("%c%c ", deck[i].rank, deck[i].suit);
    }
}

int main() {
    srand(time(NULL));

    Card deck[52];
    int i;

    //initialize deck
    for (i = 0; i < 52; i++) {
        deck[i].rank = 'A' + i % 13;
        deck[i].suit = 'S' + i / 13;
    }

    int num_players = 2;
    int num_cards = 5;
    int pot = 0;

    Card hand[num_players][num_cards];

    //deal cards
    for (i = 0; i < num_players; i++) {
        for (int j = 0; j < num_cards; j++) {
            int card_index = rand() % 52;
            hand[i][j] = deck[card_index];
            deck[card_index] = deck[52 - 1];
            deck[52 - 1] = deck[0];
            deck[0] = hand[i][j];
        }
    }

    //evaluate hands
    int best_hand = 0;
    for (i = 1; i < num_players; i++) {
        if (hand[i][0].rank > hand[best_hand][0].rank) {
            best_hand = i;
        }
    }

    printf("Player %d wins with ", best_hand);
    deal(hand[best_hand], num_cards, num_cards);
    printf("\n");

    return 0;
}