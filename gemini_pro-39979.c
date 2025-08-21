//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of rows and columns in the bingo card
#define ROWS 5
#define COLS 5

// Define the number of numbers to draw
#define NUMBERS 75

// Define the minimum and maximum numbers to draw
#define MIN 1
#define MAX 75

// Define the prize for getting a bingo
#define PRIZE "A shiny new suit of armor!"

// Create a data structure to represent a bingo card
typedef struct bingo_card {
  int numbers[ROWS][COLS];
  int marked[ROWS][COLS];
} bingo_card;

// Create a function to initialize a bingo card
void initialize_card(bingo_card *card) {
  // Initialize the numbers on the card
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      card->numbers[i][j] = (i * COLS) + j + 1;
    }
  }

  // Initialize the marked numbers on the card
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      card->marked[i][j] = 0;
    }
  }
}

// Create a function to draw a random number
int draw_number() {
  return (rand() % (MAX - MIN + 1)) + MIN;
}

// Create a function to mark a number on a bingo card
void mark_number(bingo_card *card, int number) {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      if (card->numbers[i][j] == number) {
        card->marked[i][j] = 1;
      }
    }
  }
}

// Create a function to check if a bingo card has won
int check_for_bingo(bingo_card *card) {
  // Check for horizontal bingos
  for (int i = 0; i < ROWS; i++) {
    int count = 0;
    for (int j = 0; j < COLS; j++) {
      if (card->marked[i][j] == 1) {
        count++;
      }
    }
    if (count == COLS) {
      return 1;
    }
  }

  // Check for vertical bingos
  for (int j = 0; j < COLS; j++) {
    int count = 0;
    for (int i = 0; i < ROWS; i++) {
      if (card->marked[i][j] == 1) {
        count++;
      }
    }
    if (count == ROWS) {
      return 1;
    }
  }

  // Check for diagonal bingos
  int count1 = 0;
  int count2 = 0;
  for (int i = 0; i < ROWS; i++) {
    if (card->marked[i][i] == 1) {
      count1++;
    }
    if (card->marked[i][ROWS - i - 1] == 1) {
      count2++;
    }
  }
  if (count1 == ROWS || count2 == ROWS) {
    return 1;
  }

  // No bingo yet
  return 0;
}

// Create a function to play a game of bingo
void play_bingo() {
  // Create a bingo card
  bingo_card card;
  initialize_card(&card);

  // Draw numbers until someone gets a bingo
  int numbers_drawn = 0;
  int winner = 0;
  while (!winner && numbers_drawn < NUMBERS) {
    // Draw a number
    int number = draw_number();

    // Mark the number on the card
    mark_number(&card, number);

    // Check for a bingo
    winner = check_for_bingo(&card);

    // Increment the number of numbers drawn
    numbers_drawn++;
  }

  // Print the winning card
  if (winner) {
    printf("The winning card is:\n");
    for (int i = 0; i < ROWS; i++) {
      for (int j = 0; j < COLS; j++) {
        printf("%2d ", card.numbers[i][j]);
      }
      printf("\n");
    }

    // Print the prize
    printf("Congratulations! You have won %s\n", PRIZE);
  } else {
    printf("Sorry, you did not win this game of bingo.\n");
  }
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Play a game of bingo
  play_bingo();

  return 0;
}