//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Bingo card dimensions
#define ROWS 5
#define COLS 5

// Bingo card
int card[ROWS][COLS];

// Bingo numbers
int numbers[100];

// Function to generate a random bingo card
void generate_card() {
  // Initialize the card with zeros
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      card[i][j] = 0;
    }
  }

  // Generate random numbers for the card
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      int number;
      do {
        number = rand() % 100 + 1;
      } while (card[i][j] == number);
      card[i][j] = number;
    }
  }
}

// Function to print the bingo card
void print_card() {
  printf("Your bingo card:\n");
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      printf("%3d ", card[i][j]);
    }
    printf("\n");
  }
}

// Function to generate the bingo numbers
void generate_numbers() {
  // Initialize the array with zeros
  for (int i = 0; i < 100; i++) {
    numbers[i] = 0;
  }

  // Generate random numbers for the array
  for (int i = 0; i < 100; i++) {
    int number;
    do {
      number = rand() % 100 + 1;
    } while (numbers[i] == number);
    numbers[i] = number;
  }
}

// Function to check if a number is on the bingo card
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

// Function to play bingo
void play_bingo() {
  // Generate the bingo card
  generate_card();

  // Print the bingo card
  print_card();

  // Generate the bingo numbers
  generate_numbers();

  // Play the game
  int number;
  while ((number = numbers[rand() % 100]) != 0) {
    printf("The number is: %d\n", number);
    if (check_number(number)) {
      printf("You got a hit!\n");
    }
  }

  // Check if the player won
  int count = 0;
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      if (card[i][j] == 0) {
        count++;
      }
    }
  }

  if (count == ROWS * COLS) {
    printf("Congratulations! You won!\n");
  } else {
    printf("Sorry, you didn't win.\n");
  }
}

int main() {
  // Set the random seed
  srand(time(NULL));

  // Play bingo
  play_bingo();

  return 0;
}