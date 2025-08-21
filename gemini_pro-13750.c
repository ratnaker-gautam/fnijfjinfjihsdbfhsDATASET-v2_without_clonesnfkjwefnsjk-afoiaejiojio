//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: genius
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

// Create a bingo card
int card[ROWS][COLS];

// Create an array to store the drawn numbers
int drawn_numbers[MAX_NUMBER];

// Create a function to initialize the bingo card
void initialize_card() {
  // Initialize the bingo card with random numbers
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      card[i][j] = rand() % MAX_NUMBER + 1;
    }
  }
}

// Create a function to mark a number on the bingo card
void mark_number(int number) {
  // Loop through the bingo card and mark the number if it is found
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      if (card[i][j] == number) {
        card[i][j] = -1;
      }
    }
  }
}

// Create a function to draw a random number
int draw_number() {
  // Generate a random number between 1 and MAX_NUMBER
  int number = rand() % MAX_NUMBER + 1;

  // Check if the number has already been drawn
  while (drawn_numbers[number] == 1) {
    number = rand() % MAX_NUMBER + 1;
  }

  // Mark the number as drawn
  drawn_numbers[number] = 1;

  // Return the drawn number
  return number;
}

// Create a function to check if the player has won
int check_win() {
  // Check if the player has won horizontally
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

  // Check if the player has won vertically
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

  // Check if the player has won diagonally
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

  // The player has not won yet
  return 0;
}

// Create a function to print the bingo card
void print_card() {
  // Print the bingo card
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      printf("%d ", card[i][j]);
    }
    printf("\n");
  }
}

// Create a function to play the bingo game
void play_game() {
  // Initialize the bingo card
  initialize_card();

  // Print the bingo card
  printf("Your bingo card:\n");
  print_card();

  // Draw numbers until the player wins or all numbers have been drawn
  int drawn_count = 0;
  int number;
  while (drawn_count < MAX_NUMBER && !check_win()) {
    // Draw a random number
    number = draw_number();

    // Mark the number on the bingo card
    mark_number(number);

    // Print the drawn number
    printf("Drawn number: %d\n", number);

    // Print the bingo card
    printf("Your bingo card:\n");
    print_card();

    // Increment the drawn count
    drawn_count++;
  }

  // Check if the player has won
  if (check_win()) {
    printf("You won!\n");
  } else {
    printf("You lost.\n");
  }
}

// Main function
int main() {
  // Set the random seed
  srand(time(NULL));

  // Play the bingo game
  play_game();

  return 0;
}