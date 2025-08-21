//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: calm
#include <stdio.h>
#include <stdlib.h>

#define MAX_BINGO_CARDS 5
#define MAX_NUM_BALLS 20

typedef struct BingoCard {
  int numbers[MAX_NUM_BALLS];
  int numBalls;
  int isWon;
} BingoCard;

BingoCard cards[MAX_BINGO_CARDS];

void drawBall() {
  int num = rand() % MAX_NUM_BALLS + 1;
  for (int i = 0; i < MAX_BINGO_CARDS; i++) {
    for (int j = 0; j < cards[i].numBalls; j++) {
      if (cards[i].numbers[j] == num) {
        cards[i].isWon = 1;
      }
    }
  }
}

int main() {
  for (int i = 0; i < MAX_BINGO_CARDS; i++) {
    cards[i].numBalls = rand() % 5 + 1;
    for (int j = 0; j < cards[i].numBalls; j++) {
      cards[i].numbers[j] = rand() % MAX_NUM_BALLS + 1;
    }
  }

  for (int i = 0; i < MAX_BINGO_CARDS; i++) {
    printf("Card %d:\n", i + 1);
    for (int j = 0; j < cards[i].numBalls; j++) {
      printf("%d ", cards[i].numbers[j]);
    }
    printf("\n");
  }

  drawBall();

  for (int i = 0; i < MAX_BINGO_CARDS; i++) {
    if (cards[i].isWon) {
      printf("Card %d won!", i + 1);
    }
  }

  return 0;
}