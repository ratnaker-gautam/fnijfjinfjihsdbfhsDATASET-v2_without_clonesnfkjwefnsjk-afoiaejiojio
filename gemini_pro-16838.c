//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the bingo card size
#define CARD_SIZE 5

// Define the number of rows and columns in the bingo card
#define ROWS 5
#define COLS 5

// Define the maximum number that can be drawn
#define MAX_NUMBER 75

// Define the number of numbers to draw
#define NUM_DRAWS 75

// Create a bingo card
int card[CARD_SIZE][CARD_SIZE];

// Create an array to store the numbers that have been drawn
int drawn_numbers[MAX_NUMBER];

// Create a function to initialize the bingo card
void init_card() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate a random number for each cell in the bingo card
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      card[i][j] = rand() % MAX_NUMBER + 1;
    }
  }
}

// Create a function to print the bingo card
void print_card() {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      printf("%2d ", card[i][j]);
    }
    printf("\n");
  }
}

// Create a function to draw a number
int draw_number() {
  // Generate a random number
  int number = rand() % MAX_NUMBER + 1;

  // Check if the number has already been drawn
  while (drawn_numbers[number] == 1) {
    number = rand() % MAX_NUMBER + 1;
  }

  // Mark the number as drawn
  drawn_numbers[number] = 1;

  // Return the number
  return number;
}

// Create a function to check if a number is on the bingo card
int check_card(int number) {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      if (card[i][j] == number) {
        return 1;
      }
    }
  }

  // The number is not on the bingo card
  return 0;
}

// Create a function to check if the bingo card has won
int check_win() {
  // Check if any of the rows have won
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

  // Check if any of the columns have won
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

  // Check if any of the diagonals have won
  int count1 = 0;
  int count2 = 0;
  for (int i = 0; i < ROWS; i++) {
    if (card[i][i] == -1) {
      count1++;
    }
    if (card[i][ROWS - i - 1] == -1) {
      count2++;
    }
  }
  if (count1 == ROWS || count2 == ROWS) {
    return 1;
  }

  // The bingo card has not won
  return 0;
}

// Create a function to play the bingo game
void play_bingo() {
  // Initialize the bingo card
  init_card();

  // Print the bingo card
  print_card();

  // Draw numbers until someone wins
  int drawn_count = 0;
  while (!check_win()) {
    // Draw a number
    int number = draw_number();
    drawn_count++;

    // Check if the number is on the bingo card
    if (check_card(number)) {
      // Mark the number as crossed off
      for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
          if (card[i][j] == number) {
            card[i][j] = -1;
          }
        }
      }

      // Print the bingo card
      print_card();
    }
  }

  // Someone has won!
  printf("Bingo! The winning number was %d.\n", drawn_count);
}

// Main function
int main() {
  // Play the bingo game
  play_bingo();

  return 0;
}