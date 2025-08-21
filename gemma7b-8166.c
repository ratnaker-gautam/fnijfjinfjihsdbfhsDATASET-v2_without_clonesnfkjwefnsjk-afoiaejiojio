//Gemma-7B DATASET v1.0 Category: Poker Game ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARDS 52
#define MAX_BET 1000

typedef struct Card {
    int number;
    char suit;
} Card;

typedef struct Player {
    char name[20];
    int chips;
    Card hand[2];
} Player;

void dealCards(Player *p) {
    srand(time(NULL));
    p->hand[0].number = rand() % NUM_CARDS;
    p->hand[0].suit = 'H' + rand() % 4;
    p->hand[1].number = rand() % NUM_CARDS;
    p->hand[1].suit = 'H' + rand() % 4;
}

int compareHands(Card *c1, Card *c2) {
    if (c1->number > c2->number) {
        return 1;
    } else if (c1->number < c2->number) {
        return -1;
    } else {
        return 0;
    }
}

int main() {
    Player p1, p2;
    dealCards(&p1);
    dealCards(&p2);

    if (compareHands(&p1.hand[0], &p2.hand[0]) == 1) {
        printf("%s won the hand!\n", p1.name);
    } else if (compareHands(&p1.hand[0], &p2.hand[0]) == -1) {
        printf("%s won the hand!\n", p2.name);
    } else {
        printf("It's a draw.\n");
    }

    return 0;
}