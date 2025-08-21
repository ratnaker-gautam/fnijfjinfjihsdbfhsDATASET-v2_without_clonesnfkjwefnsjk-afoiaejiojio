//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the size of the bingo card
#define CARD_SIZE 5

// Define the number of rows and columns in the bingo card
#define ROWS 5
#define COLS 5

// Define the range of numbers that can be called
#define MIN_NUMBER 1
#define MAX_NUMBER 75

// Define the number of numbers to call before the game ends
#define NUM_CALLS 75

// Create a bingo card
int card[CARD_SIZE][CARD_SIZE];

// Create an array to store the called numbers
int called_numbers[NUM_CALLS];

// Function to generate a random number
int generate_random_number(int min, int max) {
  return (rand() % (max - min + 1)) + min;
}

// Function to initialize the bingo card
void initialize_card() {
  for (int i = 0; i < CARD_SIZE; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      card[i][j] = 0;
    }
  }
}

// Function to populate the bingo card with random numbers
void populate_card() {
  for (int i = 0; i < CARD_SIZE; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      int number = generate_random_number(MIN_NUMBER, MAX_NUMBER);
      while (card[i][j] == number) {
        number = generate_random_number(MIN_NUMBER, MAX_NUMBER);
      }
      card[i][j] = number;
    }
  }
}

// Function to print the bingo card
void print_card() {
  for (int i = 0; i < CARD_SIZE; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      printf("%2d ", card[i][j]);
    }
    printf("\n");
  }
}

// Function to call a random number
int call_number() {
  int number = generate_random_number(MIN_NUMBER, MAX_NUMBER);
  while (called_numbers[number] == 1) {
    number = generate_random_number(MIN_NUMBER, MAX_NUMBER);
  }
  called_numbers[number] = 1;
  return number;
}

// Function to check if a number is on the bingo card
int check_number(int number) {
  for (int i = 0; i < CARD_SIZE; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      if (card[i][j] == number) {
        return 1;
      }
    }
  }
  return 0;
}

// Function to check if the bingo card has won
int check_win() {
  // Check for horizontal wins
  for (int i = 0; i < CARD_SIZE; i++) {
    int count = 0;
    for (int j = 0; j < CARD_SIZE; j++) {
      if (card[i][j] == 0) {
        count++;
      }
    }
    if (count == CARD_SIZE) {
      return 1;
    }
  }

  // Check for vertical wins
  for (int i = 0; i < CARD_SIZE; i++) {
    int count = 0;
    for (int j = 0; j < CARD_SIZE; j++) {
      if (card[j][i] == 0) {
        count++;
      }
    }
    if (count == CARD_SIZE) {
      return 1;
    }
  }

  // Check for diagonal wins
  int count1 = 0;
  for (int i = 0; i < CARD_SIZE; i++) {
    if (card[i][i] == 0) {
      count1++;
    }
  }
  if (count1 == CARD_SIZE) {
    return 1;
  }

  int count2 = 0;
  for (int i = 0; i < CARD_SIZE; i++) {
    if (card[i][CARD_SIZE - 1 - i] == 0) {
      count2++;
    }
  }
  if (count2 == CARD_SIZE) {
    return 1;
  }

  // No win yet
  return 0;
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Initialize the bingo card
  initialize_card();

  // Populate the bingo card with random numbers
  populate_card();

  // Print the bingo card
  print_card();

  // Call numbers until a winner is declared
  int win = 0;
  for (int i = 0; i < NUM_CALLS && !win; i++) {
    // Call a random number
    int number = call_number();

    // Check if the number is on the bingo card
    if (check_number(number)) {
      // Mark the number as called
      for (int j = 0; j < CARD_SIZE; j++) {
        for (int k = 0; k < CARD_SIZE; k++) {
          if (card[j][k] == number) {
            card[j][k] = 0;
          }
        }
      }

      // Print the bingo card
      print_card();

      // Check if the bingo card has won
      win = check_win();
    }
  }

  // Declare the winner
  if (win) {
    printf("Congratulations! You won!\n");
  } else {
    printf("Sorry, you lost.\n");
  }

  return 0;
}