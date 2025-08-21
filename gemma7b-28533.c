//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BINGO_NUMS 9

typedef struct BingoCard {
  int numbers[MAX_BINGO_NUMS];
  int numWins;
} BingoCard;

void initializeBingoCard(BingoCard *card) {
  for (int i = 0; i < MAX_BINGO_NUMS; i++) {
    card->numbers[i] = 0;
  }
  card->numWins = 0;
}

void markBingoCard(BingoCard *card, int num) {
  for (int i = 0; i < MAX_BINGO_NUMS; i++) {
    if (card->numbers[i] == num) {
      card->numbers[i] = -1;
    }
  }
}

int checkBingoCard(BingoCard *card) {
  for (int i = 0; i < MAX_BINGO_NUMS; i++) {
    if (card->numbers[i] != -1) {
      return 0;
    }
  }
  return 1;
}

int main() {
  BingoCard card;
  initializeBingoCard(&card);

  // Generate random numbers for the draw
  srand(time(NULL));
  int drawNum = rand() % MAX_BINGO_NUMS + 1;

  // Mark the card
  markBingoCard(&card, drawNum);

  // Check if the card has won
  if (checkBingoCard(&card)) {
    printf("You have won!");
  } else {
    printf("Sorry, you have not won.");
  }

  return 0;
}