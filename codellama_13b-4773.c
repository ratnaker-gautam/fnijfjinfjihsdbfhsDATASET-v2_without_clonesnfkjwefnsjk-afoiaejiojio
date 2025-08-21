//Code Llama-13B DATASET v1.0 Category: Memory Game ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARDS 10
#define NUM_PLAYERS 2

typedef struct {
  int suit;
  int rank;
} Card;

void print_card(Card card) {
  switch (card.suit) {
    case 0:
      printf("Clubs: ");
      break;
    case 1:
      printf("Diamonds: ");
      break;
    case 2:
      printf("Hearts: ");
      break;
    case 3:
      printf("Spades: ");
      break;
  }

  switch (card.rank) {
    case 1:
      printf("Ace");
      break;
    case 2:
      printf("Two");
      break;
    case 3:
      printf("Three");
      break;
    case 4:
      printf("Four");
      break;
    case 5:
      printf("Five");
      break;
    case 6:
      printf("Six");
      break;
    case 7:
      printf("Seven");
      break;
    case 8:
      printf("Eight");
      break;
    case 9:
      printf("Nine");
      break;
    case 10:
      printf("Ten");
      break;
    case 11:
      printf("Jack");
      break;
    case 12:
      printf("Queen");
      break;
    case 13:
      printf("King");
      break;
  }

  printf("\n");
}

void shuffle_cards(Card cards[], int n) {
  srand(time(NULL));
  for (int i = 0; i < n; i++) {
    int j = rand() % (n - i) + i;
    Card temp = cards[i];
    cards[i] = cards[j];
    cards[j] = temp;
  }
}

void print_cards(Card cards[], int n) {
  for (int i = 0; i < n; i++) {
    print_card(cards[i]);
  }
}

int main() {
  Card cards[NUM_CARDS];

  for (int i = 0; i < NUM_CARDS; i++) {
    cards[i].suit = i % 4;
    cards[i].rank = i % 13 + 1;
  }

  shuffle_cards(cards, NUM_CARDS);

  print_cards(cards, NUM_CARDS);

  return 0;
}