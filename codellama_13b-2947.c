//Code Llama-13B DATASET v1.0 Category: Bingo Simulator ; Style: visionary
// Bingo Simulator Example Program in a Visionary Style

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random number between 1 and 100
int randBetween(int min, int max) {
  return min + (int)(((double)rand() / RAND_MAX) * (max - min + 1));
}

// Function to print the bingo card
void printCard(int card[5][5]) {
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      printf("%3d ", card[i][j]);
    }
    printf("\n");
  }
}

// Function to check if the card has a bingo
int checkBingo(int card[5][5]) {
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      if (card[i][j] == -1) {
        return 1;
      }
    }
  }
  return 0;
}

int main() {
  int card[5][5] = {{0}};
  int numbers[15];
  int num_called = 0;
  int num_won = 0;

  // Initialize the card with random numbers
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      card[i][j] = randBetween(1, 100);
    }
  }

  // Initialize the numbers to be called
  for (int i = 0; i < 15; i++) {
    numbers[i] = randBetween(1, 100);
  }

  // Print the initial card
  printCard(card);

  // Call the numbers
  for (int i = 0; i < 15; i++) {
    for (int j = 0; j < 5; j++) {
      for (int k = 0; k < 5; k++) {
        if (card[j][k] == numbers[i]) {
          card[j][k] = -1;
          num_called++;
        }
      }
    }
    printCard(card);
    if (checkBingo(card)) {
      num_won++;
      break;
    }
  }

  // Print the final result
  printf("You won %d out of %d bingo rounds!\n", num_won, num_called);

  return 0;
}