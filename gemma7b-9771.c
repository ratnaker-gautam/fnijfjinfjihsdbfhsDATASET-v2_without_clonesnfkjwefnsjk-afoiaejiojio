//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 99

typedef struct BingoCard {
  int numbers[MAX_NUM];
  int marked[MAX_NUM];
  int linesCompleted;
  int columnsCompleted;
  int bingo;
} BingoCard;

void initializeBingoCard(BingoCard *card) {
  for (int i = 0; i < MAX_NUM; i++) {
    card->numbers[i] = 0;
    card->marked[i] = 0;
  }
  card->linesCompleted = 0;
  card->columnsCompleted = 0;
  card->bingo = 0;
}

void generateBingoNumbers(BingoCard *card) {
  for (int i = 0; i < MAX_NUM; i++) {
    card->numbers[i] = rand() % MAX_NUM + 1;
  }
}

void markBingoCard(BingoCard *card, int number) {
  for (int i = 0; i < MAX_NUM; i++) {
    if (card->numbers[i] == number) {
      card->marked[i] = 1;
    }
  }
}

void checkBingo(BingoCard *card) {
  // Check lines
  for (int i = 0; i < MAX_NUM; i++) {
    int lineCompleted = 1;
    for (int j = 0; j < 5; j++) {
      if (card->marked[i + j] == 0) {
        lineCompleted = 0;
      }
    }
    if (lineCompleted) {
      card->linesCompleted++;
    }
  }

  // Check columns
  for (int j = 0; j < 5; j++) {
    int columnCompleted = 1;
    for (int i = 0; i < MAX_NUM; i++) {
      if (card->marked[i] == 0) {
        columnCompleted = 0;
      }
    }
    if (columnCompleted) {
      card->columnsCompleted++;
    }
  }

  // Check for bingo
  if (card->linesCompleted == 5 || card->columnsCompleted == 5) {
    card->bingo = 1;
  }
}

int main() {
  BingoCard card;
  initializeBingoCard(&card);
  generateBingoNumbers(&card);

  // Simulate drawing numbers
  for (int i = 0; i < 20; i++) {
    int number = rand() % MAX_NUM + 1;
    markBingoCard(&card, number);
    checkBingo(&card);
  }

  if (card.bingo) {
    printf("Bingo!\n");
  } else {
    printf("No bingo.\n");
  }

  return 0;
}