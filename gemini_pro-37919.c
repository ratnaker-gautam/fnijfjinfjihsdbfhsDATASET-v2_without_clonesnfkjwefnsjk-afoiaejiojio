//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the bingo card size
#define CARD_SIZE 5

// Define the number of rows and columns in the bingo card
#define ROWS 5
#define COLS 5

// Define the bingo card
int card[ROWS][COLS];

// Define the bingo numbers
int numbers[100];

// Define the current bingo number
int current_number;

// Function to initialize the bingo card
void init_card() {
  // Initialize the bingo card with random numbers
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      card[i][j] = rand() % 100 + 1;
    }
  }
}

// Function to print the bingo card
void print_card() {
  // Print the bingo card
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      printf("%d ", card[i][j]);
    }
    printf("\n");
  }
}

// Function to generate the bingo numbers
void generate_numbers() {
  // Generate the bingo numbers
  for (int i = 0; i < 100; i++) {
    numbers[i] = rand() % 100 + 1;
  }
}

// Function to draw a bingo number
void draw_number() {
  // Draw a random bingo number
  current_number = numbers[rand() % 100];
}

// Function to check if a number is on the bingo card
int check_number(int number) {
  // Check if the number is on the bingo card
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      if (card[i][j] == number) {
        return 1;
      }
    }
  }
  return 0;
}

// Function to check if there is a winner
int check_winner() {
  // Check if there is a winner
  for (int i = 0; i < ROWS; i++) {
    int row_count = 0;
    for (int j = 0; j < COLS; j++) {
      if (card[i][j] == current_number) {
        row_count++;
      }
    }
    if (row_count == COLS) {
      return 1;
    }
  }

  for (int j = 0; j < COLS; j++) {
    int col_count = 0;
    for (int i = 0; i < ROWS; i++) {
      if (card[i][j] == current_number) {
        col_count++;
      }
    }
    if (col_count == ROWS) {
      return 1;
    }
  }

  int diag1_count = 0;
  for (int i = 0; i < ROWS; i++) {
    if (card[i][i] == current_number) {
      diag1_count++;
    }
  }
  if (diag1_count == ROWS) {
    return 1;
  }

  int diag2_count = 0;
  for (int i = 0; i < ROWS; i++) {
    if (card[i][ROWS - i - 1] == current_number) {
      diag2_count++;
    }
  }
  if (diag2_count == ROWS) {
    return 1;
  }

  return 0;
}

// Main function
int main() {
  // Initialize the random seed
  srand(time(NULL));

  // Initialize the bingo card
  init_card();

  // Print the bingo card
  print_card();

  // Generate the bingo numbers
  generate_numbers();

  // Draw the first bingo number
  draw_number();

  // Loop until there is a winner
  while (!check_winner()) {
    // Draw a new bingo number
    draw_number();

    // Check if the number is on the bingo card
    if (check_number(current_number)) {
      // Mark the number on the bingo card
      for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
          if (card[i][j] == current_number) {
            card[i][j] = -1;
          }
        }
      }

      // Print the bingo card
      print_card();
    }
  }

  // Print the winning message
  printf("Congratulations! You won!\n");

  return 0;
}