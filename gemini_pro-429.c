//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROWS 5
#define NUM_COLS 5
#define NUM_NUMBERS 75

// Function to generate a random number between 1 and NUM_NUMBERS
int generate_random_number() {
  return (rand() % NUM_NUMBERS) + 1;
}

// Function to check if a number is in a bingo card
int check_number_in_card(int number, int card[NUM_ROWS][NUM_COLS]) {
  for (int i = 0; i < NUM_ROWS; i++) {
    for (int j = 0; j < NUM_COLS; j++) {
      if (card[i][j] == number) {
        return 1;
      }
    }
  }
  return 0;
}

// Function to mark a number on a bingo card
void mark_number_on_card(int number, int card[NUM_ROWS][NUM_COLS]) {
  for (int i = 0; i < NUM_ROWS; i++) {
    for (int j = 0; j < NUM_COLS; j++) {
      if (card[i][j] == number) {
        card[i][j] = -1;
      }
    }
  }
}

// Function to check if a bingo card is a winner
int check_for_winner(int card[NUM_ROWS][NUM_COLS]) {
  // Check rows
  for (int i = 0; i < NUM_ROWS; i++) {
    int sum = 0;
    for (int j = 0; j < NUM_COLS; j++) {
      sum += card[i][j];
    }
    if (sum == -5) {
      return 1;
    }
  }

  // Check columns
  for (int i = 0; i < NUM_COLS; i++) {
    int sum = 0;
    for (int j = 0; j < NUM_ROWS; j++) {
      sum += card[j][i];
    }
    if (sum == -5) {
      return 1;
    }
  }

  // Check diagonals
  int sum1 = 0;
  int sum2 = 0;
  for (int i = 0; i < NUM_ROWS; i++) {
    sum1 += card[i][i];
    sum2 += card[i][NUM_COLS - 1 - i];
  }
  if (sum1 == -5 || sum2 == -5) {
    return 1;
  }

  return 0;
}

// Function to print a bingo card
void print_card(int card[NUM_ROWS][NUM_COLS]) {
  for (int i = 0; i < NUM_ROWS; i++) {
    for (int j = 0; j < NUM_COLS; j++) {
      printf("%2d ", card[i][j]);
    }
    printf("\n");
  }
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Create a bingo card
  int card[NUM_ROWS][NUM_COLS];
  for (int i = 0; i < NUM_ROWS; i++) {
    for (int j = 0; j < NUM_COLS; j++) {
      card[i][j] = 0;
    }
  }

  // Generate random numbers and mark them on the card
  int numbers_drawn = 0;
  while (numbers_drawn < NUM_NUMBERS) {
    int number = generate_random_number();
    if (!check_number_in_card(number, card)) {
      mark_number_on_card(number, card);
      numbers_drawn++;
    }
  }

  // Print the bingo card
  printf("Here is your bingo card:\n");
  print_card(card);

  // Play the game
  int number;
  while (!check_for_winner(card)) {
    printf("Enter a number: ");
    scanf("%d", &number);
    if (check_number_in_card(number, card)) {
      mark_number_on_card(number, card);
      print_card(card);
    } else {
      printf("That number is not on your card.\n");
    }
  }

  // Congratulate the player
  printf("Congratulations! You won!\n");

  return 0;
}