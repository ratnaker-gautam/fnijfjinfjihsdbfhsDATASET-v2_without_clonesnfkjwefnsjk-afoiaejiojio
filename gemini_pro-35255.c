//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Bingo card dimensions
#define CARD_WIDTH 5
#define CARD_HEIGHT 5

// Number of bingo cards to generate
#define NUM_CARDS 10

// Maximum number to generate
#define MAX_NUMBER 75

// Function to generate a random number between min and max
int get_random_number(int min, int max) {
  return rand() % (max - min + 1) + min;
}

// Function to generate a bingo card
void generate_card(int card[CARD_WIDTH][CARD_HEIGHT]) {
  // Initialize the card with zeros
  for (int i = 0; i < CARD_WIDTH; i++) {
    for (int j = 0; j < CARD_HEIGHT; j++) {
      card[i][j] = 0;
    }
  }

  // Generate a random number for each cell in the card
  for (int i = 0; i < CARD_WIDTH; i++) {
    for (int j = 0; j < CARD_HEIGHT; j++) {
      int number = get_random_number(1, MAX_NUMBER);

      // Make sure the number is not already on the card
      while (card[i][j] != 0) {
        number = get_random_number(1, MAX_NUMBER);
      }

      card[i][j] = number;
    }
  }
}

// Function to print a bingo card
void print_card(int card[CARD_WIDTH][CARD_HEIGHT]) {
  for (int i = 0; i < CARD_WIDTH; i++) {
    for (int j = 0; j < CARD_HEIGHT; j++) {
      printf("%d ", card[i][j]);
    }
    printf("\n");
  }
}

// Function to check if a card has won
int check_card(int card[CARD_WIDTH][CARD_HEIGHT], int numbers_called[]) {
  // Check each row
  for (int i = 0; i < CARD_WIDTH; i++) {
    int count = 0;
    for (int j = 0; j < CARD_HEIGHT; j++) {
      for (int k = 0; k < MAX_NUMBER; k++) {
        if (card[i][j] == numbers_called[k]) {
          count++;
        }
      }
    }
    if (count == CARD_WIDTH) {
      return 1;
    }
  }

  // Check each column
  for (int j = 0; j < CARD_HEIGHT; j++) {
    int count = 0;
    for (int i = 0; i < CARD_WIDTH; i++) {
      for (int k = 0; k < MAX_NUMBER; k++) {
        if (card[i][j] == numbers_called[k]) {
          count++;
        }
      }
    }
    if (count == CARD_HEIGHT) {
      return 1;
    }
  }

  // Check each diagonal
  int count = 0;
  for (int i = 0; i < CARD_WIDTH; i++) {
    for (int j = 0; j < CARD_HEIGHT; j++) {
      if (i == j) {
        for (int k = 0; k < MAX_NUMBER; k++) {
          if (card[i][j] == numbers_called[k]) {
            count++;
          }
        }
      }
    }
  }
  if (count == CARD_WIDTH) {
    return 1;
  }

  count = 0;
  for (int i = 0; i < CARD_WIDTH; i++) {
    for (int j = 0; j < CARD_HEIGHT; j++) {
      if (i + j == CARD_WIDTH - 1) {
        for (int k = 0; k < MAX_NUMBER; k++) {
          if (card[i][j] == numbers_called[k]) {
            count++;
          }
        }
      }
    }
  }
  if (count == CARD_WIDTH) {
    return 1;
  }

  return 0;
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate bingo cards
  int cards[NUM_CARDS][CARD_WIDTH][CARD_HEIGHT];
  for (int i = 0; i < NUM_CARDS; i++) {
    generate_card(cards[i]);
  }

  // Print the bingo cards
  for (int i = 0; i < NUM_CARDS; i++) {
    printf("Card %d:\n", i + 1);
    print_card(cards[i]);
    printf("\n");
  }

  // Generate numbers to call
  int numbers_called[MAX_NUMBER];
  for (int i = 0; i < MAX_NUMBER; i++) {
    numbers_called[i] = 0;
  }

  int number;
  while ((number = get_random_number(1, MAX_NUMBER)) != -1) {
    // Mark the number as called
    numbers_called[number - 1] = 1;

    // Check if any of the cards have won
    for (int i = 0; i < NUM_CARDS; i++) {
      if (check_card(cards[i], numbers_called)) {
        printf("Card %d has won!\n", i + 1);
        return 0;
      }
    }
  }

  return 0;
}