//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct BingoCard {
  int numbers[5][5];
  int freeSpaces;
  int bingoNumber;
} BingoCard;

void generateBingoCard(BingoCard *card) {
  srand(time(NULL));
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      card->numbers[i][j] = rand() % 90 + 1;
    }
  }
  card->freeSpaces = 24;
  card->bingoNumber = -1;
}

void markBingoCard(BingoCard *card, int number) {
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      if (card->numbers[i][j] == number) {
        card->numbers[i][j] = -1;
        card->freeSpaces--;
      }
    }
  }
  if (card->freeSpaces == 0) {
    card->bingoNumber = number;
  }
}

int main() {
  BingoCard card;
  generateBingoCard(&card);
  markBingoCard(&card, 25);
  markBingoCard(&card, 50);
  markBingoCard(&card, 75);
  markBingoCard(&card, 32);
  markBingoCard(&card, 14);

  if (card.bingoNumber != -1) {
    printf("Bingo! The winning number is %d.", card.bingoNumber);
  } else {
    printf("Sorry, you have not won.");
  }

  return 0;
}