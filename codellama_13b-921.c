//Code Llama-13B DATASET v1.0 Category: Poker Game ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_SUITS 4
#define NUM_RANKS 13
#define NUM_HAND 5

typedef struct {
  int suit;
  int rank;
} Card;

void print_card(Card card) {
  switch (card.suit) {
    case 0:
      printf("Spades ");
      break;
    case 1:
      printf("Hearts ");
      break;
    case 2:
      printf("Diamonds ");
      break;
    case 3:
      printf("Clubs ");
      break;
  }

  switch (card.rank) {
    case 1:
      printf("Ace ");
      break;
    case 2:
      printf("Two ");
      break;
    case 3:
      printf("Three ");
      break;
    case 4:
      printf("Four ");
      break;
    case 5:
      printf("Five ");
      break;
    case 6:
      printf("Six ");
      break;
    case 7:
      printf("Seven ");
      break;
    case 8:
      printf("Eight ");
      break;
    case 9:
      printf("Nine ");
      break;
    case 10:
      printf("Ten ");
      break;
    case 11:
      printf("Jack ");
      break;
    case 12:
      printf("Queen ");
      break;
    case 13:
      printf("King ");
      break;
  }
}

void print_hand(Card *hand) {
  for (int i = 0; i < NUM_HAND; i++) {
    print_card(hand[i]);
  }
  printf("\n");
}

void deal_hand(Card *hand) {
  for (int i = 0; i < NUM_HAND; i++) {
    hand[i].suit = rand() % NUM_SUITS;
    hand[i].rank = rand() % NUM_RANKS + 1;
  }
}

int main() {
  Card hand[NUM_HAND];

  srand(time(NULL));
  deal_hand(hand);
  print_hand(hand);

  return 0;
}