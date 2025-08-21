//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the bingo card size
#define ROWS 5
#define COLS 5

// Create the bingo card
int card[ROWS][COLS];

// Create an array of all possible numbers
int numbers[75];

// Initialize the bingo card
void init_card() {
  // Set all card values to 0
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      card[i][j] = 0;
    }
  }

  // Generate a random number for each cell
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      card[i][j] = rand() % 75 + 1;
    }
  }
}

// Print the bingo card
void print_card() {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      printf("%2d ", card[i][j]);
    }
    printf("\n");
  }
}

// Check if a number is on the bingo card
int check_number(int number) {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      if (card[i][j] == number) {
        return 1;
      }
    }
  }
  return 0;
}

// Mark a number on the bingo card
void mark_number(int number) {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      if (card[i][j] == number) {
        card[i][j] = -1;
      }
    }
  }
}

// Check if the bingo card has won
int check_win() {
  // Check rows
  for (int i = 0; i < ROWS; i++) {
    int count = 0;
    for (int j = 0; j < COLS; j++) {
      if (card[i][j] == -1) {
        count++;
      }
    }
    if (count == COLS) {
      return 1;
    }
  }

  // Check columns
  for (int j = 0; j < COLS; j++) {
    int count = 0;
    for (int i = 0; i < ROWS; i++) {
      if (card[i][j] == -1) {
        count++;
      }
    }
    if (count == ROWS) {
      return 1;
    }
  }

  // Check diagonals
  int count_diag1 = 0;
  int count_diag2 = 0;
  for (int i = 0; i < ROWS; i++) {
    if (card[i][i] == -1) {
      count_diag1++;
    }
    if (card[i][ROWS - 1 - i] == -1) {
      count_diag2++;
    }
  }
  if (count_diag1 == ROWS || count_diag2 == ROWS) {
    return 1;
  }

  return 0;
}

// Play the bingo game
void play_bingo() {
  // Initialize the game
  init_card();
  print_card();

  // Generate random numbers until someone wins
  int number;
  while (!check_win()) {
    // Generate a random number
    number = rand() % 75 + 1;

    // Check if the number is on the card
    if (check_number(number)) {
      // Mark the number on the card
      mark_number(number);

      // Print the updated card
      print_card();
    }
  }

  // Declare the winner
  printf("Congratulations! You won!\n");
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Play the bingo game
  play_bingo();

  return 0;
}