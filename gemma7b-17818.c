//Gemma-7B DATASET v1.0 Category: Poker Game ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARDS 52
#define MAX_BET 100

typedef struct Card {
    int suit;
    int number;
} Card;

typedef struct Player {
    char name[20];
    int chips;
    Card hand[2];
} Player;

void dealCards(Player *p) {
    srand(time(NULL));
    p->hand[0].suit = rand() % 4;
    p->hand[0].number = rand() % 13 + 1;
    p->hand[1].suit = rand() % 4;
    p->hand[1].number = rand() % 13 + 1;
}

void showHand(Card *h) {
    printf("%c%d ", h->suit, h->number);
}

int calculateWin(Card *c1, Card *c2) {
    if (c1->suit == c2->suit) {
        return 0;
    } else if (c1->suit > c2->suit) {
        return 1;
    } else {
        return -1;
    }
}

int main() {
    Player p1, p2;
    dealCards(&p1);
    dealCards(&p2);

    showHand(p1.hand);
    showHand(p2.hand);

    int win = calculateWin(p1.hand, p2.hand);

    if (win == 0) {
        printf("It's a draw!");
    } else if (win == 1) {
        printf("%s won!", p1.name);
    } else {
        printf("%s won!", p2.name);
    }

    return 0;
}