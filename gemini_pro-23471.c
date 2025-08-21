//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BALLS 75
#define NUM_ROWS 5
#define NUM_COLS 5

typedef struct {
  int numbers[NUM_ROWS][NUM_COLS];
} BingoCard;

void printCard(BingoCard card) {
  for (int i = 0; i < NUM_ROWS; i++) {
    for (int j = 0; j < NUM_COLS; j++) {
      printf("%2d ", card.numbers[i][j]);
    }
    printf("\n");
  }
}

int checkRow(BingoCard card, int row) {
  for (int i = 0; i < NUM_COLS; i++) {
    if (card.numbers[row][i] != -1) {
      return 0;
    }
  }
  return 1;
}

int checkCol(BingoCard card, int col) {
  for (int i = 0; i < NUM_ROWS; i++) {
    if (card.numbers[i][col] != -1) {
      return 0;
    }
  }
  return 1;
}

int checkDiag1(BingoCard card) {
  for (int i = 0; i < NUM_ROWS; i++) {
    if (card.numbers[i][i] != -1) {
      return 0;
    }
  }
  return 1;
}

int checkDiag2(BingoCard card) {
  for (int i = 0; i < NUM_ROWS; i++) {
    if (card.numbers[i][NUM_COLS - i - 1] != -1) {
      return 0;
    }
  }
  return 1;
}

int checkBingo(BingoCard card) {
  for (int i = 0; i < NUM_ROWS; i++) {
    if (checkRow(card, i)) {
      return 1;
    }
  }
  for (int i = 0; i < NUM_COLS; i++) {
    if (checkCol(card, i)) {
      return 1;
    }
  }
  if (checkDiag1(card) || checkDiag2(card)) {
    return 1;
  }
  return 0;
}

int main() {
  srand(time(NULL));

  BingoCard card;
  for (int i = 0; i < NUM_ROWS; i++) {
    for (int j = 0; j < NUM_COLS; j++) {
      card.numbers[i][j] = -1;
    }
  }

  int ballsDrawn = 0;
  while (ballsDrawn < NUM_BALLS) {
    int ball = rand() % NUM_BALLS + 1;
    for (int i = 0; i < NUM_ROWS; i++) {
      for (int j = 0; j < NUM_COLS; j++) {
        if (card.numbers[i][j] == ball) {
          card.numbers[i][j] = -1;
          if (checkBingo(card)) {
            printf("Bingo!\n");
            printCard(card);
            return 0;
          }
        }
      }
    }
    ballsDrawn++;
  }

  printf("No winner.\n");
  return 0;
}