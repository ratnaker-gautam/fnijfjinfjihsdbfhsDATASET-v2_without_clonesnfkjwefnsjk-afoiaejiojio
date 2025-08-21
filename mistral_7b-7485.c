//MISTRAL-7B DATASET v1.0 Category: Bingo Simulator ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 5
#define COLS 5
#define MAX_BALLS 75

void printBingoCard(int card[ROWS][COLS]);
void generateBallNumbers(int balls[MAX_BALLS]);
void checkBingo(int card[ROWS][COLS], int balls[MAX_BALLS], int *bingo);

int main(void) {
  int card[ROWS][COLS], balls[MAX_BALLS], bingo = 0;

  srand(time(NULL));

  printf("Generating a random bingo card:\n");
  printBingoCard(card);

  printf("\nGenerating %d random balls:\n", MAX_BALLS);
  generateBallNumbers(balls);

  printf("\nChecking for bingo:\n");
  checkBingo(card, balls, &bingo);

  if (bingo)
    printf("\nBingo! Congratulations!\n");
  else
    printf("\nNo bingo this time.\n");

  return 0;
}

void printBingoCard(int card[ROWS][COLS]) {
  int i, j;

  for (i = 0; i < ROWS; i++) {
    for (j = 0; j < COLS; j++)
      printf("%2d ", card[i][j]);
    printf("\n");
  }
}

void generateBallNumbers(int balls[MAX_BALLS]) {
  int i;

  for (i = 0; i < MAX_BALLS; i++) {
    balls[i] = rand() % 75 + 1;
    printf("%2d ", balls[i]);
  }
  printf("\n");
}

void checkBingo(int card[ROWS][COLS], int balls[MAX_BALLS], int *bingo) {
  int i, j, k, bingoLines = 0, bingoColumns = 0, diag1 = 0, diag2 = 0;

  for (i = 0; i < ROWS; i++) {
    for (j = 0; j < COLS; j++) {
      for (k = 0; k < MAX_BALLS; k++) {
        if (card[i][j] == balls[k]) {
          card[i][j] = -1;
          if (i == ROWS - 1)
            bingoLines++;
          if (j == COLS - 1)
            bingoColumns++;
        }
      }
    }
  }

  for (i = 0; i < COLS; i++) {
    for (j = 0; j < ROWS; j++) {
      if (card[j][i] != -1)
        continue;
      diag1 += 1;
    }
    if (diag1 == ROWS) {
      *bingo = 1;
      return;
    }
    diag1 = 0;
  }

  for (i = 0; i < ROWS; i++) {
    for (j = 0; j < COLS; j++) {
      if (card[i][j] != -1)
        continue;
      diag2 += 1;
    }
    if (diag2 == COLS) {
      *bingo = 1;
      return;
    }
    diag2 = 0;
  }

  if (bingoLines == ROWS || bingoColumns == COLS)
    *bingo = 1;
}