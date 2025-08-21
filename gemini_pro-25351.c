//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_SIZE 5
#define NUM_CALLS 75
#define WINNING_NUMBERS 5

// Function to generate a random number between 1 and NUM_CALLS
int generate_random_number() {
  return rand() % NUM_CALLS + 1;
}

// Function to check if a number is in a bingo card
int is_number_in_card(int number, int card[BINGO_SIZE][BINGO_SIZE]) {
  for (int i = 0; i < BINGO_SIZE; i++) {
    for (int j = 0; j < BINGO_SIZE; j++) {
      if (card[i][j] == number) {
        return 1;
      }
    }
  }

  return 0;
}

// Function to mark a number on a bingo card
void mark_number_on_card(int number, int card[BINGO_SIZE][BINGO_SIZE]) {
  for (int i = 0; i < BINGO_SIZE; i++) {
    for (int j = 0; j < BINGO_SIZE; j++) {
      if (card[i][j] == number) {
        card[i][j] = -1;
      }
    }
  }
}

// Function to check if a bingo card has won
int has_card_won(int card[BINGO_SIZE][BINGO_SIZE]) {
  // Check rows
  for (int i = 0; i < BINGO_SIZE; i++) {
    int count = 0;
    for (int j = 0; j < BINGO_SIZE; j++) {
      if (card[i][j] == -1) {
        count++;
      }
    }
    if (count == BINGO_SIZE) {
      return 1;
    }
  }

  // Check columns
  for (int i = 0; i < BINGO_SIZE; i++) {
    int count = 0;
    for (int j = 0; j < BINGO_SIZE; j++) {
      if (card[j][i] == -1) {
        count++;
      }
    }
    if (count == BINGO_SIZE) {
      return 1;
    }
  }

  // Check diagonals
  int count_diagonal1 = 0;
  int count_diagonal2 = 0;
  for (int i = 0; i < BINGO_SIZE; i++) {
    if (card[i][i] == -1) {
      count_diagonal1++;
    }
    if (card[i][BINGO_SIZE - i - 1] == -1) {
      count_diagonal2++;
    }
  }
  if (count_diagonal1 == BINGO_SIZE || count_diagonal2 == BINGO_SIZE) {
    return 1;
  }

  return 0;
}

// Function to print a bingo card
void print_card(int card[BINGO_SIZE][BINGO_SIZE]) {
  for (int i = 0; i < BINGO_SIZE; i++) {
    for (int j = 0; j < BINGO_SIZE; j++) {
      printf("%2d ", card[i][j]);
    }
    printf("\n");
  }
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Create a bingo card
  int card[BINGO_SIZE][BINGO_SIZE];
  for (int i = 0; i < BINGO_SIZE; i++) {
    for (int j = 0; j < BINGO_SIZE; j++) {
      card[i][j] = generate_random_number();
    }
  }

  // Print the bingo card
  printf("Your bingo card:\n");
  print_card(card);

  // Generate random numbers and mark them on the card
  int called_numbers[NUM_CALLS];
  for (int i = 0; i < NUM_CALLS; i++) {
    int number = generate_random_number();
    called_numbers[i] = number;
    printf("Called number: %d\n", number);

    if (is_number_in_card(number, card)) {
      mark_number_on_card(number, card);
      print_card(card);

      if (has_card_won(card)) {
        printf("You won!\n");
        break;
      }
    }
  }

  if (!has_card_won(card)) {
    printf("You lost.\n");
  }

  return 0;
}