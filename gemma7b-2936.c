//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 25
#define NUM_BINGO_CARDS 5

typedef struct BingoCard {
  int numbers[MAX_NUM];
  int markedNumbers[MAX_NUM];
  int winningLines[NUM_BINGO_CARDS];
} BingoCard;

void initializeBingoCard(BingoCard *card) {
  for (int i = 0; i < MAX_NUM; i++) {
    card->numbers[i] = 0;
    card->markedNumbers[i] = 0;
  }

  for (int i = 0; i < NUM_BINGO_CARDS; i++) {
    card->winningLines[i] = 0;
  }
}

void generateBingoNumbers(BingoCard *card) {
  srand(time(NULL));

  for (int i = 0; i < MAX_NUM; i++) {
    card->numbers[i] = rand() % MAX_NUM + 1;
  }
}

void markNumber(BingoCard *card, int number) {
  for (int i = 0; i < MAX_NUM; i++) {
    if (card->numbers[i] == number) {
      card->markedNumbers[i] = 1;
    }
  }
}

int checkWinningLines(BingoCard *card) {
  for (int i = 0; i < NUM_BINGO_CARDS; i++) {
    int winningLine = 0;

    // Check rows
    for (int j = 0; j < MAX_NUM; j++) {
      if (card->markedNumbers[j] == 1) {
        winningLine++;
      }
    }

    // Check columns
    for (int j = 0; j < MAX_NUM; j++) {
      int columnWon = 0;
      for (int k = 0; k < NUM_BINGO_CARDS; k++) {
        if (card->markedNumbers[k * MAX_NUM + j] == 1) {
          columnWon++;
        }
      }

      if (columnWon == NUM_BINGO_CARDS) {
        winningLine++;
      }
    }

    // Check diagonals
    if (winningLine == 0) {
      int diag1Won = 0;
      int diag2Won = 0;

      for (int i = 0; i < MAX_NUM; i++) {
        if (card->markedNumbers[i] == 1) {
          if (i % 5 == 0) {
            diag1Won++;
          } else if (i % 5 == 4) {
            diag2Won++;
          }
        }
      }

      if (diag1Won == NUM_BINGO_CARDS || diag2Won == NUM_BINGO_CARDS) {
        winningLine++;
      }
    }

    if (winningLine == NUM_BINGO_CARDS) {
      return 1;
    }
  }

  return 0;
}

int main() {
  BingoCard cards[NUM_BINGO_CARDS];

  for (int i = 0; i < NUM_BINGO_CARDS; i++) {
    initializeBingoCard(&cards[i]);
  }

  generateBingoNumbers(&cards[0]);

  markNumber(&cards[0], 12);
  markNumber(&cards[0], 15);
  markNumber(&cards[0], 19);

  if (checkWinningLines(&cards[0])) {
    printf("Congratulations! You won!");
  } else {
    printf("Sorry, you lose.");
  }

  return 0;
}