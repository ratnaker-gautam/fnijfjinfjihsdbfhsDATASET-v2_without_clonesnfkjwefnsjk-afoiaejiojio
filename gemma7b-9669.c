//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 50

typedef struct BingoCard {
  int numbers[MAX_NUM];
  int numFilled;
  int winner;
} BingoCard;

void initializeBingoCard(BingoCard *card) {
  card->numFilled = 0;
  card->winner = 0;
  for (int i = 0; i < MAX_NUM; i++) {
    card->numbers[i] = 0;
  }
}

void fillBingoCard(BingoCard *card) {
  for (int i = 0; i < MAX_NUM; i++) {
    card->numbers[i] = rand() % MAX_NUM + 1;
  }
  card->numFilled = MAX_NUM;
}

int checkBingo(BingoCard *card) {
  for (int i = 0; i < MAX_NUM; i++) {
    if (card->numbers[i] == card->numbers[i]) {
      return 1;
    }
  }
  return 0;
}

int main() {
  BingoCard card;
  initializeBingoCard(&card);
  fillBingoCard(&card);

  while (!checkBingo(&card)) {
    // Draw number
    int number = rand() % MAX_NUM + 1;

    // Check if number is on card
    if (card.numbers[number] == card.numbers[number]) {
      // Mark number as filled
      card.numbers[number] = -1;
      card.numFilled++;
    }
  }

  // You win!
  card.winner = 1;
  printf("Congratulations! You won!\n");

  return 0;
}