//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the bingo card
#define CARD_SIZE 5
int card[CARD_SIZE][CARD_SIZE];

// Define the bingo numbers
int numbers[75];

// Initialize the bingo card
void init_card() {
  for (int i = 0; i < CARD_SIZE; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      card[i][j] = 0;
    }
  }
}

// Generate a random bingo number
int generate_number() {
  int number = rand() % 75 + 1;
  return number;
}

// Mark the bingo card
void mark_card(int number) {
  for (int i = 0; i < CARD_SIZE; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      if (card[i][j] == number) {
        card[i][j] = -1;
      }
    }
  }
}

// Check if the bingo card has won
int check_win() {
  // Check rows
  for (int i = 0; i < CARD_SIZE; i++) {
    int count = 0;
    for (int j = 0; j < CARD_SIZE; j++) {
      if (card[i][j] == -1) {
        count++;
      }
    }
    if (count == CARD_SIZE) {
      return 1;
    }
  }

  // Check columns
  for (int j = 0; j < CARD_SIZE; j++) {
    int count = 0;
    for (int i = 0; i < CARD_SIZE; i++) {
      if (card[i][j] == -1) {
        count++;
      }
    }
    if (count == CARD_SIZE) {
      return 1;
    }
  }

  // Check diagonals
  int count1 = 0;
  for (int i = 0; i < CARD_SIZE; i++) {
    if (card[i][i] == -1) {
      count1++;
    }
  }
  if (count1 == CARD_SIZE) {
    return 1;
  }

  int count2 = 0;
  for (int i = 0; i < CARD_SIZE; i++) {
    if (card[i][CARD_SIZE - i - 1] == -1) {
      count2++;
    }
  }
  if (count2 == CARD_SIZE) {
    return 1;
  }

  // No win
  return 0;
}

// Print the bingo card
void print_card() {
  for (int i = 0; i < CARD_SIZE; i++) {
    for (int j = 0; j < CARD_SIZE; j++) {
      if (card[i][j] == -1) {
        printf(" X ");
      } else {
        printf(" %2d ", card[i][j]);
      }
    }
    printf("\n");
  }
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Initialize the bingo card
  init_card();

  // Generate the bingo numbers
  for (int i = 0; i < 75; i++) {
    numbers[i] = generate_number();
  }

  // Play the bingo game
  int winning_number = 0;
  int won = 0;
  for (int i = 0; i < 75; i++) {
    // Draw a number
    int number = numbers[i];

    // Mark the bingo card
    mark_card(number);

    // Print the bingo card
    printf("Drawn number: %2d\n", number);
    print_card();

    // Check if the bingo card has won
    won = check_win();
    if (won) {
      winning_number = number;
      break;
    }
  }

  // Print the winning message
  if (won) {
    printf("You won! The winning number is %d.\n", winning_number);
  } else {
    printf("You lost! Better luck next time.\n");
  }

  return 0;
}