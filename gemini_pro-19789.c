//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// The main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Declare the bingo card
  int bingoCard[5][5];

  // Initialize the bingo card with random numbers
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      bingoCard[i][j] = rand() % 90 + 1;
    }
  }

  // Print the bingo card
  printf("Your bingo card:\n");
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      printf("%d ", bingoCard[i][j]);
    }
    printf("\n");
  }

  // Get the numbers called
  int numbersCalled[90];
  for (int i = 0; i < 90; i++) {
    numbersCalled[i] = rand() % 90 + 1;
  }

  // Play the game
  int bingo = 0;
  int count = 0;
  while (!bingo && count < 90) {
    // Get the next number called
    int numberCalled = numbersCalled[count];

    // Check if the number is on the bingo card
    for (int i = 0; i < 5; i++) {
      for (int j = 0; j < 5; j++) {
        if (bingoCard[i][j] == numberCalled) {
          // Mark the number as called
          bingoCard[i][j] = -1;

          // Check if there is a bingo
          if (checkBingo(bingoCard)) {
            bingo = 1;
            break;
          }
        }
      }
    }

    // Increment the count
    count++;
  }

  // Print the results
  if (bingo) {
    printf("You won!\n");
  } else {
    printf("You lost!\n");
  }

  return 0;
}

// Check if there is a bingo
int checkBingo(int bingoCard[5][5]) {
  // Check the rows
  for (int i = 0; i < 5; i++) {
    int count = 0;
    for (int j = 0; j < 5; j++) {
      if (bingoCard[i][j] == -1) {
        count++;
      }
    }
    if (count == 5) {
      return 1;
    }
  }

  // Check the columns
  for (int i = 0; i < 5; i++) {
    int count = 0;
    for (int j = 0; j < 5; j++) {
      if (bingoCard[j][i] == -1) {
        count++;
      }
    }
    if (count == 5) {
      return 1;
    }
  }

  // Check the diagonals
  int count1 = 0;
  int count2 = 0;
  for (int i = 0; i < 5; i++) {
    if (bingoCard[i][i] == -1) {
      count1++;
    }
    if (bingoCard[i][4 - i] == -1) {
      count2++;
    }
  }
  if (count1 == 5 || count2 == 5) {
    return 1;
  }

  // No bingo
  return 0;
}