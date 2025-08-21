//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BINGO_CARDS 10
#define NUM_BALLS 20

typedef struct BingoCard {
  int numbers[5][5];
  int calledNumbers[5][5];
  int score;
} BingoCard;

void generateBingoCard(BingoCard *card) {
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      card->numbers[i][j] = rand() % NUM_BALLS + 1;
    }
  }
}

void markBingoCard(BingoCard *card, int number) {
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      if (card->numbers[i][j] == number) {
        card->calledNumbers[i][j] = 1;
      }
    }
  }
}

int calculateBingoScore(BingoCard *card) {
  int score = 0;
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      if (card->calledNumbers[i][j] == 1) {
        score++;
      }
    }
  }

  return score;
}

int main() {
  BingoCard cards[NUM_BINGO_CARDS];
  for (int i = 0; i < NUM_BINGO_CARDS; i++) {
    generateBingoCard(&cards[i]);
  }

  int balls[NUM_BALLS];
  for (int i = 0; i < NUM_BALLS; i++) {
    balls[i] = rand() % NUM_BALLS + 1;
  }

  for (int i = 0; i < NUM_BALLS; i++) {
    for (int j = 0; j < NUM_BINGO_CARDS; j++) {
      markBingoCard(&cards[j], balls[i]);
    }
  }

  for (int i = 0; i < NUM_BINGO_CARDS; i++) {
    printf("Bingo card %d score: %d\n", i + 1, calculateBingoScore(&cards[i]));
  }

  return 0;
}