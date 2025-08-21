//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: surrealist
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define BINGO_SIZE 5

// The bingo card
int card[BINGO_SIZE][BINGO_SIZE];

// The numbers that have been called
int called[BINGO_SIZE * BINGO_SIZE];
int called_count = 0;

// Function to generate a random number between 1 and 90
int get_random_number() {
  return rand() % 90 + 1;
}

// Function to mark a number on the bingo card
void mark_number(int number) {
  for (int i = 0; i < BINGO_SIZE; i++) {
    for (int j = 0; j < BINGO_SIZE; j++) {
      if (card[i][j] == number) {
        card[i][j] = -1;
      }
    }
  }
}

// Function to check if the player has won
int check_for_win() {
  // Check for rows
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

  // Check for columns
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

  // Check for diagonals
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

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate the bingo card
  for (int i = 0; i < BINGO_SIZE; i++) {
    for (int j = 0; j < BINGO_SIZE; j++) {
      card[i][j] = get_random_number();
    }
  }

  // Print the bingo card
  printf("Your bingo card:\n");
  for (int i = 0; i < BINGO_SIZE; i++) {
    for (int j = 0; j < BINGO_SIZE; j++) {
      printf("%d ", card[i][j]);
    }
    printf("\n");
  }

  // Loop until the player wins
  while (!check_for_win()) {
    // Get a random number
    int number = get_random_number();

    // Check if the number has already been called
    int found = 0;
    for (int i = 0; i < called_count; i++) {
      if (called[i] == number) {
        found = 1;
        break;
      }
    }

    // If the number has not been called, add it to the list of called numbers and mark it on the bingo card
    if (!found) {
      called[called_count] = number;
      called_count++;
      mark_number(number);
    }

    // Print the list of called numbers
    printf("Called numbers: ");
    for (int i = 0; i < called_count; i++) {
      printf("%d ", called[i]);
    }
    printf("\n");
  }

  // Print the winning message
  printf("You win!\n");

  return 0;
}