//Gemma-7B DATASET v1.0 Category: Memory Game ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_CARDS 52
#define ROUNDS 3

typedef struct Card {
  int number;
  char suit;
} Card;

void shuffleCards(Card *cards) {
  for (int i = 0; i < NUM_CARDS; i++) {
    int r = rand() % NUM_CARDS;
    Card temp = cards[i];
    cards[i] = cards[r];
    cards[r] = temp;
  }
}

int playRound(Card *cards) {
  // Deal two cards
  Card card1 = cards[0];
  Card card2 = cards[1];

  // Compare cards
  if (card1.number == card2.number) {
    return 0;
  } else {
    return 1;
  }
}

int main() {
  // Initialize cards
  Card cards[NUM_CARDS];
  for (int i = 0; i < NUM_CARDS; i++) {
    cards[i].number = i + 1;
    cards[i].suit = 'H' + i % 4;
  }

  // Shuffle cards
  shuffleCards(cards);

  // Play rounds
  for (int r = 0; r < ROUNDS; r++) {
    if (playRound(cards) == 0) {
      printf("Round %d: Match!\n", r + 1);
    } else {
      printf("Round %d: No match.\n", r + 1);
    }
  }

  return 0;
}