//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_SIZE 5
#define BINGO_NUMBERS 75

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Create the bingo board
  int bingoBoard[BINGO_SIZE][BINGO_SIZE];
  for (int i = 0; i < BINGO_SIZE; i++) {
    for (int j = 0; j < BINGO_SIZE; j++) {
      bingoBoard[i][j] = 0;
    }
  }

  // Generate the random numbers
  int numbers[BINGO_NUMBERS];
  for (int i = 0; i < BINGO_NUMBERS; i++) {
    numbers[i] = i + 1;
  }

  for (int i = 0; i < BINGO_NUMBERS; i++) {
    int index1 = rand() % BINGO_NUMBERS;
    int index2 = rand() % BINGO_NUMBERS;

    // Swap the numbers
    int temp = numbers[index1];
    numbers[index1] = numbers[index2];
    numbers[index2] = temp;
  }

  // Fill the bingo board with the random numbers
  int index = 0;
  for (int i = 0; i < BINGO_SIZE; i++) {
    for (int j = 0; j < BINGO_SIZE; j++) {
      bingoBoard[i][j] = numbers[index++];
    }
  }

  // Print the bingo board
  printf("Bingo Board:\n");
  for (int i = 0; i < BINGO_SIZE; i++) {
    for (int j = 0; j < BINGO_SIZE; j++) {
      printf("%d ", bingoBoard[i][j]);
    }
    printf("\n");
  }

  // Get the input from the user
  int input;
  printf("Enter a number to mark off: ");
  scanf("%d", &input);

  // Mark off the number on the bingo board
  for (int i = 0; i < BINGO_SIZE; i++) {
    for (int j = 0; j < BINGO_SIZE; j++) {
      if (bingoBoard[i][j] == input) {
        bingoBoard[i][j] = -1;
      }
    }
  }

  // Check for a winner
  int bingo = 1;
  for (int i = 0; i < BINGO_SIZE; i++) {
    // Check for a horizontal bingo
    int count = 0;
    for (int j = 0; j < BINGO_SIZE; j++) {
      if (bingoBoard[i][j] == -1) {
        count++;
      }
    }
    if (count == BINGO_SIZE) {
      bingo = 0;
    }

    // Check for a vertical bingo
    count = 0;
    for (int j = 0; j < BINGO_SIZE; j++) {
      if (bingoBoard[j][i] == -1) {
        count++;
      }
    }
    if (count == BINGO_SIZE) {
      bingo = 0;
    }
  }

  // Check for a diagonal bingo
  int count = 0;
  for (int i = 0; i < BINGO_SIZE; i++) {
    if (bingoBoard[i][i] == -1) {
      count++;
    }
  }
  if (count == BINGO_SIZE) {
    bingo = 0;
  }

  count = 0;
  for (int i = 0; i < BINGO_SIZE; i++) {
    if (bingoBoard[i][BINGO_SIZE - 1 - i] == -1) {
      count++;
    }
  }
  if (count == BINGO_SIZE) {
    bingo = 0;
  }

  // Print the result
  if (bingo == 1) {
    printf("No Bingo!\n");
  } else {
    printf("Bingo!\n");
  }

  return 0;
}