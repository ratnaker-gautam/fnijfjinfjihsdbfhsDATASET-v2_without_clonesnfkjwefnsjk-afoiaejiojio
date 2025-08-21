//GEMINI-pro DATASET v1.0 Category: Table Game ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
  int value;
  char suit;
} Card;

Card deck[52];
int num_cards_left;

void init_deck() {
  int i, j;
  char suits[] = {'S', 'H', 'D', 'C'};
  for (i = 0; i < 4; i++) {
    for (j = 0; j < 13; j++) {
      deck[i * 13 + j].value = j + 1;
      deck[i * 13 + j].suit = suits[i];
    }
  }
  num_cards_left = 52;
}

void shuffle_deck() {
  int i, j;
  Card temp;
  for (i = 0; i < 52; i++) {
    j = rand() % 52;
    temp = deck[i];
    deck[i] = deck[j];
    deck[j] = temp;
  }
}

Card draw_card() {
  if (num_cards_left == 0) {
    printf("No cards left in the deck!\n");
    exit(1);
  }
  num_cards_left--;
  return deck[num_cards_left];
}

void print_card(Card card) {
  char *values[] = {
    "Ace", "Two", "Three", "Four", "Five",
    "Six", "Seven", "Eight", "Nine", "Ten",
    "Jack", "Queen", "King"
  };
  printf("%s of %c\n", values[card.value - 1], card.suit);
}

int main() {
  srand(time(NULL));
  init_deck();
  shuffle_deck();

  Card card1 = draw_card();
  Card card2 = draw_card();

  printf("The first card is: ");
  print_card(card1);
  printf("The second card is: ");
  print_card(card2);

  return 0;
}