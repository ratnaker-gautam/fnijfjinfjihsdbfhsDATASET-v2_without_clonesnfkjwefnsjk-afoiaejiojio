//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROWS 5
#define NUM_COLS 5
#define NUM_NUMBERS 75

// Function to generate a random number between 1 and 75
int randomNumber() {
  return (rand() % NUM_NUMBERS) + 1;
}

// Function to check if a number is in a bingo card
int checkNumber(int card[NUM_ROWS][NUM_COLS], int number) {
  for (int i = 0; i < NUM_ROWS; i++) {
    for (int j = 0; j < NUM_COLS; j++) {
      if (card[i][j] == number) {
        return 1;
      }
    }
  }
  return 0;
}

// Function to print a bingo card
void printCard(int card[NUM_ROWS][NUM_COLS]) {
  for (int i = 0; i < NUM_ROWS; i++) {
    for (int j = 0; j < NUM_COLS; j++) {
      printf("%d ", card[i][j]);
    }
    printf("\n");
  }
}

// Function to play a game of bingo
void playBingo() {
  // Create a bingo card
  int card[NUM_ROWS][NUM_COLS];
  for (int i = 0; i < NUM_ROWS; i++) {
    for (int j = 0; j < NUM_COLS; j++) {
      card[i][j] = randomNumber();
    }
  }

  // Print the bingo card
  printf("Your bingo card:\n");
  printCard(card);

  // Generate random numbers until someone wins
  int numbers[NUM_NUMBERS];
  int numNumbers = 0;
  int winner = 0;
  while (!winner) {
    // Generate a random number
    int number = randomNumber();

    // Check if the number has already been generated
    int found = 0;
    for (int i = 0; i < numNumbers; i++) {
      if (numbers[i] == number) {
        found = 1;
        break;
      }
    }

    // If the number has not been generated, add it to the list of numbers
    if (!found) {
      numbers[numNumbers] = number;
      numNumbers++;

      // Check if the number is on the bingo card
      if (checkNumber(card, number)) {
        // Mark the number on the bingo card
        for (int i = 0; i < NUM_ROWS; i++) {
          for (int j = 0; j < NUM_COLS; j++) {
            if (card[i][j] == number) {
              card[i][j] = -1;
            }
          }
        }

        // Check if the player has won
        int won = 1;
        for (int i = 0; i < NUM_ROWS; i++) {
          int rowWon = 1;
          int colWon = 1;
          for (int j = 0; j < NUM_COLS; j++) {
            if (card[i][j] != -1) {
              rowWon = 0;
            }
            if (card[j][i] != -1) {
              colWon = 0;
            }
          }
          if (rowWon || colWon) {
            won = 1;
            break;
          }
        }

        // If the player has won, print the winning message
        if (won) {
          printf("You win!\n");
          winner = 1;
        }
      }
    }
  }
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Play a game of bingo
  playBingo();

  return 0;
}