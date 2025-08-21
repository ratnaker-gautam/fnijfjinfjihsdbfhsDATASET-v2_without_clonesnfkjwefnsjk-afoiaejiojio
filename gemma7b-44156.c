//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BINGO_CARDS 10
#define MAX_BALLS 20

typedef struct BingoCard {
  int numbers[5][5];
  int wins[5];
  char card_id[20];
} BingoCard;

void initializeBingoCard(BingoCard *card) {
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      card->numbers[i][j] = 0;
    }
  }

  card->wins[0] = 0;
  card->wins[1] = 0;
  card->wins[2] = 0;
  card->wins[3] = 0;
  card->wins[4] = 0;

  strcpy(card->card_id, "");
}

void drawBall(BingoCard *card) {
  int number = rand() % MAX_BALLS + 1;

  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      if (card->numbers[i][j] == number) {
        card->numbers[i][j] = -1;
      }
    }
  }

  card->wins[0]++;
  if (card->wins[0] == 5) {
    card->wins[1] = 1;
  }
  if (card->wins[1] == 5) {
    card->wins[2] = 1;
  }
  if (card->wins[2] == 5) {
    card->wins[3] = 1;
  }
  if (card->wins[3] == 5) {
    card->wins[4] = 1;
  }
}

int main() {
  BingoCard cards[MAX_BINGO_CARDS];

  for (int i = 0; i < MAX_BINGO_CARDS; i++) {
    initializeBingoCard(&cards[i]);
  }

  // Draw balls
  for (int i = 0; i < 100; i++) {
    for (int j = 0; j < MAX_BINGO_CARDS; j++) {
      drawBall(&cards[j]);
    }
  }

  // Check for winners
  for (int i = 0; i < MAX_BINGO_CARDS; i++) {
    if (cards[i].wins[4] == 1) {
      printf("Winner: %s\n", cards[i].card_id);
    }
  }

  return 0;
}