//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 5
#define NUM_CALLS 75

// Function to generate a random number between 1 and 75
int generate_number() {
  return rand() % 75 + 1;
}

// Function to check if a number is in a bingo card
int check_number(int number, int card[SIZE][SIZE]) {
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      if (card[i][j] == number) {
        return 1;
      }
    }
  }
  return 0;
}

// Function to print a bingo card
void print_card(int card[SIZE][SIZE]) {
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      printf("%2d ", card[i][j]);
    }
    printf("\n");
  }
}

// Function to play bingo
void play_bingo(int calls[NUM_CALLS], int card[SIZE][SIZE]) {
  int called_numbers[NUM_CALLS];
  int num_matches = 0;

  // Loop through the bingo calls
  for (int i = 0; i < NUM_CALLS; i++) {
    int number = calls[i];
    called_numbers[i] = number;

    // Check if the number is in the bingo card
    if (check_number(number, card)) {
      num_matches++;
    }

    // Check if the player has won
    if (num_matches >= 5) {
      printf("BINGO! You won!\n");
      break;
    }
  }

  if (num_matches < 5) {
    printf("Sorry, you lost.\n");
  }
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate a bingo card
  int card[SIZE][SIZE];
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      card[i][j] = generate_number();
    }
  }

  // Print the bingo card
  printf("Your bingo card:\n");
  print_card(card);

  // Generate the bingo calls
  int calls[NUM_CALLS];
  for (int i = 0; i < NUM_CALLS; i++) {
    calls[i] = generate_number();
  }

  // Play bingo
  play_bingo(calls, card);

  return 0;
}