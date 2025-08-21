//Code Llama-13B DATASET v1.0 Category: Bingo Simulator ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BINGO_CARDS 5
#define MAX_BINGO_NUMBERS 5

// Structure to represent a Bingo card
typedef struct {
  int numbers[MAX_BINGO_NUMBERS];
  int marked[MAX_BINGO_NUMBERS];
} BingoCard;

// Function to generate a random number between 1 and 75
int get_random_number() {
  return rand() % 75 + 1;
}

// Function to check if a card is a bingo
int is_bingo(BingoCard* card) {
  int row_count[5] = {0, 0, 0, 0, 0};
  int col_count[5] = {0, 0, 0, 0, 0};

  // Check rows
  for (int i = 0; i < MAX_BINGO_NUMBERS; i++) {
    for (int j = 0; j < MAX_BINGO_NUMBERS; j++) {
      if (card->numbers[i] == card->marked[j]) {
        row_count[i]++;
      }
    }
  }

  // Check columns
  for (int i = 0; i < MAX_BINGO_NUMBERS; i++) {
    for (int j = 0; j < MAX_BINGO_NUMBERS; j++) {
      if (card->numbers[j] == card->marked[i]) {
        col_count[i]++;
      }
    }
  }

  // Check if any row or column has 5 numbers
  for (int i = 0; i < MAX_BINGO_NUMBERS; i++) {
    if (row_count[i] == 5 || col_count[i] == 5) {
      return 1;
    }
  }

  return 0;
}

// Function to mark a number on a card
void mark_number(BingoCard* card, int number) {
  for (int i = 0; i < MAX_BINGO_NUMBERS; i++) {
    if (card->numbers[i] == number) {
      card->marked[i] = 1;
    }
  }
}

// Main function
int main() {
  // Create a BingoCard array
  BingoCard cards[MAX_BINGO_CARDS];

  // Initialize the cards
  for (int i = 0; i < MAX_BINGO_CARDS; i++) {
    for (int j = 0; j < MAX_BINGO_NUMBERS; j++) {
      cards[i].numbers[j] = get_random_number();
      cards[i].marked[j] = 0;
    }
  }

  // Draw numbers until a bingo is called
  while (1) {
    int number = get_random_number();
    printf("Drawing number %d\n", number);

    // Mark the number on each card
    for (int i = 0; i < MAX_BINGO_CARDS; i++) {
      mark_number(&cards[i], number);
    }

    // Check if any card has a bingo
    for (int i = 0; i < MAX_BINGO_CARDS; i++) {
      if (is_bingo(&cards[i])) {
        printf("Bingo! Card %d has a bingo!\n", i);
        return 0;
      }
    }
  }

  return 0;
}