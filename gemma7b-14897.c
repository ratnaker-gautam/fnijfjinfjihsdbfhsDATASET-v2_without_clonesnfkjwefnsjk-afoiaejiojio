//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>

#define MAX_BALLS 20
#define MAX_BINGO_CARDS 10

typedef struct BingoCard {
  int balls[MAX_BALLS];
  int cards[MAX_BINGO_CARDS];
  int cards_used;
  int wins;
} BingoCard;

void initialize_bingo_card(BingoCard *card) {
  card->cards_used = 0;
  card->wins = 0;
  for (int i = 0; i < MAX_BALLS; i++) {
    card->balls[i] = 0;
  }
  for (int i = 0; i < MAX_BINGO_CARDS; i++) {
    card->cards[i] = 0;
  }
}

void mark_bingo_card(BingoCard *card, int ball) {
  if (card->cards_used >= MAX_BINGO_CARDS) {
    return;
  }
  card->balls[ball] = 1;
  if (check_bingo(card)) {
    card->wins++;
    card->cards_used++;
  }
}

int check_bingo(BingoCard *card) {
  for (int i = 0; i < MAX_BINGO_CARDS; i++) {
    if (card->cards[i] == 5) {
      return 1;
    }
  }
  return 0;
}

int main() {
  BingoCard cards[MAX_BINGO_CARDS];
  initialize_bingo_card(cards);

  // Simulate drawing balls
  for (int i = 0; i < MAX_BALLS; i++) {
    int ball = rand() % MAX_BALLS;
    mark_bingo_card(cards, ball);
  }

  // Check for winners
  for (int i = 0; i < MAX_BINGO_CARDS; i++) {
    if (cards[i].wins > 0) {
      printf("Winner: %d\n", cards[i].wins);
    }
  }

  return 0;
}