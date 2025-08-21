//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 5
#define NUMS 75

// The bingo card
int card[SIZE][SIZE];

// The numbers that have been called
int called[NUMS];

// The number of numbers that have been called
int called_count;

// Initialize the bingo card
void init_card() {
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      card[i][j] = 0;
    }
  }
}

// Generate a random number
int rand_num() {
  return rand() % NUMS + 1;
}

// Mark a number on the bingo card
void mark_card(int num) {
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      if (card[i][j] == num) {
        card[i][j] = -1;
      }
    }
  }
}

// Check if there is a bingo
int check_bingo() {
  // Check rows
  for (int i = 0; i < SIZE; i++) {
    int count = 0;
    for (int j = 0; j < SIZE; j++) {
      if (card[i][j] == -1) {
        count++;
      }
    }
    if (count == SIZE) {
      return 1;
    }
  }

  // Check columns
  for (int i = 0; i < SIZE; i++) {
    int count = 0;
    for (int j = 0; j < SIZE; j++) {
      if (card[j][i] == -1) {
        count++;
      }
    }
    if (count == SIZE) {
      return 1;
    }
  }

  // Check diagonals
  int count1 = 0;
  for (int i = 0; i < SIZE; i++) {
    if (card[i][i] == -1) {
      count1++;
    }
  }
  if (count1 == SIZE) {
    return 1;
  }

  int count2 = 0;
  for (int i = 0; i < SIZE; i++) {
    if (card[i][SIZE - i - 1] == -1) {
      count2++;
    }
  }
  if (count2 == SIZE) {
    return 1;
  }

  return 0;
}

// Print the bingo card
void print_card() {
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      if (card[i][j] == -1) {
        printf(" X ");
      } else {
        printf(" %d ", card[i][j]);
      }
    }
    printf("\n");
  }
}

// Play a game of bingo
void play_bingo() {
  // Initialize the bingo card
  init_card();

  // Generate the random numbers
  for (int i = 0; i < NUMS; i++) {
    called[i] = 0;
  }

  // Call the numbers
  while (called_count < NUMS) {
    int num = rand_num();
    if (called[num] == 0) {
      called[num] = 1;
      called_count++;
      mark_card(num);
      print_card();
      if (check_bingo()) {
        printf("BINGO!\n");
        break;
      }
    }
  }

  if (called_count == NUMS) {
    printf("No bingo!\n");
  }
}

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Play a game of bingo
  play_bingo();

  return 0;
}