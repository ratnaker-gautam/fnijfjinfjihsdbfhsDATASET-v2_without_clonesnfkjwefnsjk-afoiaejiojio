//Falcon2-11B DATASET v1.0 Category: Poker Game ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define NUM_CARDS 2

typedef struct Card {
    char suit[6];
    char rank[4];
} Card;

typedef struct Player {
    Card cards[NUM_CARDS];
    int score;
} Player;

int compare_hand(const void *a, const void *b) {
    Player *p1 = (Player *)a;
    Player *p2 = (Player *)b;

    if (p1->score == p2->score) {
        return 0;
    }

    if (p1->score > p2->score) {
        return 1;
    }

    return -1;
}

int main() {
    srand(time(0));

    Player player1 = { { "S", "A" }, 0 };
    Player player2 = { { "D", "Q" }, 0 };

    srand(time(0));

    Card card1[NUM_CARDS];
    Card card2[NUM_CARDS];

    for (int i = 0; i < NUM_CARDS; i++) {
        card1[i].suit[0] = 'S';
        card1[i].suit[1] = 'D';
        card1[i].suit[2] = 'C';
        card1[i].suit[3] = 'H';
        card1[i].rank[0] = 'A';
        card1[i].rank[1] = 'K';
        card1[i].rank[2] = 'Q';
        card1[i].rank[3] = 'J';

        card2[i].suit[0] = 'S';
        card2[i].suit[1] = 'D';
        card2[i].suit[2] = 'C';
        card2[i].suit[3] = 'H';
        card2[i].rank[0] = 'A';
        card2[i].rank[1] = 'K';
        card2[i].rank[2] = 'Q';
        card2[i].rank[3] = 'J';
    }

    player1.cards[0] = card1[0];
    player1.cards[1] = card1[1];
    player2.cards[0] = card2[0];
    player2.cards[1] = card2[1];

    qsort(player1.cards, 2, sizeof(Card), compare_hand);
    qsort(player2.cards, 2, sizeof(Card), compare_hand);

    if (player1.score > player2.score) {
        printf("Player 1 wins!\n");
    } else if (player1.score < player2.score) {
        printf("Player 2 wins!\n");
    } else {
        printf("It's a tie!\n");
    }

    return 0;
}