//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Bingo card dimensions
#define ROWS 5
#define COLS 5

// Number of balls to draw
#define NUM_BALLS 75

// Function to initialize the bingo card
void init_card(int card[][COLS]) {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      card[i][j] = 0;
    }
  }
}

// Function to generate a random number between 1 and NUM_BALLS
int get_random_number() {
  return (rand() % NUM_BALLS) + 1;
}

// Function to mark a number on the bingo card
void mark_number(int card[][COLS], int number) {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      if (card[i][j] == number) {
        card[i][j] = -1;
      }
    }
  }
}

// Function to check if the bingo card has won
int check_win(int card[][COLS]) {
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

  // No win yet
  return 0;
}

// Function to simulate a bingo game
void bingo(int card[][COLS], int drawn_numbers[], int num_drawn) {
  // Check if the game has been won
  if (check_win(card)) {
    printf("Bingo!\n");
    return;
  }

  // Draw the next number
  int number = get_random_number();

  // Check if the number has already been drawn
  int found = 0;
  for (int i = 0; i < num_drawn; i++) {
    if (drawn_numbers[i] == number) {
      found = 1;
      break;
    }
  }

  // If the number has not been drawn, mark it on the card
  if (!found) {
    mark_number(card, number);
    drawn_numbers[num_drawn] = number;
    num_drawn++;
  }

  // Recursively call the bingo function
  bingo(card, drawn_numbers, num_drawn);
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Initialize the bingo card
  int card[ROWS][COLS];
  init_card(card);

  // Initialize the array of drawn numbers
  int drawn_numbers[NUM_BALLS];
  for (int i = 0; i < NUM_BALLS; i++) {
    drawn_numbers[i] = 0;
  }

  // Play the bingo game
  bingo(card, drawn_numbers, 0);

  return 0;
}