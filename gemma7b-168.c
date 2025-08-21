//Gemma-7B DATASET v1.0 Category: Poker Game ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARDS 52
#define MAX_BET 100

typedef struct Card {
  int number;
  char suit;
} Card;

typedef struct Player {
  char name[20];
  int chips;
  Card hand[2];
} Player;

void deal_cards(Player *p) {
  srand(time(NULL));
  p->hand[0].number = rand() % NUM_CARDS;
  p->hand[0].suit = 'H' + rand() % 4;
  p->hand[1].number = rand() % NUM_CARDS;
  p->hand[1].suit = 'H' + rand() % 4;
}

int compare_cards(Card *c1, Card *c2) {
  if (c1->number > c2->number) {
    return 1;
  } else if (c1->number < c2->number) {
    return -1;
  } else {
    return 0;
  }
}

int main() {
  Player p1 = {"John", 1000, {{-1, 'H'}, {-1, 'H' }}};
  Player p2 = {"Mary", 500, {{-1, 'H'}, {-1, 'H' }}};

  deal_cards(&p1);
  deal_cards(&p2);

  int winner = compare_cards(p1.hand, p2.hand);

  if (winner == 1) {
    printf("John wins!");
  } else if (winner == -1) {
    printf("Mary wins!");
  } else {
    printf("It's a draw!");
  }

  return 0;
}