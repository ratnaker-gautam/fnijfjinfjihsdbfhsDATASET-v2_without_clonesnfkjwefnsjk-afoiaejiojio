//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROWS 5
#define NUM_COLS 5
#define NUM_NUMBERS_TO_DRAW 25

// Create a 5x5 bingo card
int bingo_card[NUM_ROWS][NUM_COLS];

// Create an array of all the numbers that can be drawn
int numbers_to_draw[NUM_NUMBERS_TO_DRAW];

// Create a function to initialize the bingo card
void initialize_bingo_card() {
  // Loop through each row and column of the bingo card
  for (int i = 0; i < NUM_ROWS; i++) {
    for (int j = 0; j < NUM_COLS; j++) {
      // Generate a random number between 1 and 75
      int number = rand() % 75 + 1;
      // Check if the number has already been added to the bingo card
      while (bingo_card[i][j] == number) {
        number = rand() % 75 + 1;
      }
      // Add the number to the bingo card
      bingo_card[i][j] = number;
    }
  }
}

// Create a function to draw a number
int draw_number() {
  // Generate a random index between 0 and the number of numbers to draw
  int index = rand() % NUM_NUMBERS_TO_DRAW;
  // Get the number at the index
  int number = numbers_to_draw[index];
  // Remove the number from the array of numbers to draw
  for (int i = index; i < NUM_NUMBERS_TO_DRAW - 1; i++) {
    numbers_to_draw[i] = numbers_to_draw[i + 1];
  }
  // Return the number
  return number;
}

// Create a function to check if the bingo card has won
int check_for_win() {
  // Check if any row has all of its numbers marked
  for (int i = 0; i < NUM_ROWS; i++) {
    int count = 0;
    for (int j = 0; j < NUM_COLS; j++) {
      if (bingo_card[i][j] == -1) {
        count++;
      }
    }
    if (count == NUM_COLS) {
      return 1;
    }
  }

  // Check if any column has all of its numbers marked
  for (int i = 0; i < NUM_COLS; i++) {
    int count = 0;
    for (int j = 0; j < NUM_ROWS; j++) {
      if (bingo_card[j][i] == -1) {
        count++;
      }
    }
    if (count == NUM_ROWS) {
      return 1;
    }
  }

  // Check if any diagonal has all of its numbers marked
  int count_left_to_right = 0;
  int count_right_to_left = 0;
  for (int i = 0; i < NUM_ROWS; i++) {
    if (bingo_card[i][i] == -1) {
      count_left_to_right++;
    }
    if (bingo_card[i][NUM_ROWS - i - 1] == -1) {
      count_right_to_left++;
    }
  }
  if (count_left_to_right == NUM_ROWS || count_right_to_left == NUM_ROWS) {
    return 1;
  }

  // No winning combination found
  return 0;
}

// Create a function to play the bingo game
void play_bingo() {
  // Initialize the bingo card
  initialize_bingo_card();

  // Draw numbers until someone wins
  int number;
  while ((number = draw_number()) != -1) {
    // Mark the number on the bingo card
    for (int i = 0; i < NUM_ROWS; i++) {
      for (int j = 0; j < NUM_COLS; j++) {
        if (bingo_card[i][j] == number) {
          bingo_card[i][j] = -1;
        }
      }
    }

    // Check if the bingo card has won
    if (check_for_win()) {
      // Print the winning bingo card
      printf("Winning Bingo Card:\n");
      for (int i = 0; i < NUM_ROWS; i++) {
        for (int j = 0; j < NUM_COLS; j++) {
          printf("%d ", bingo_card[i][j]);
        }
        printf("\n");
      }

      // Print the winning number
      printf("Winning Number: %d\n", number);

      // Exit the game
      break;
    }
  }

  // No one won the game
  if (number == -1) {
    printf("No one won the game.\n");
  }
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Initialize the array of numbers to draw
  for (int i = 0; i < NUM_NUMBERS_TO_DRAW; i++) {
    numbers_to_draw[i] = i + 1;
  }

  // Play the bingo game
  play_bingo();

  return 0;
}