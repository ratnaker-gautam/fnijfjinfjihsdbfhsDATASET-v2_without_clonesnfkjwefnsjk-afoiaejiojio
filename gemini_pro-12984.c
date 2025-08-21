//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define NUM_BALLS 75
#define NUM_CARDS 4
#define NUM_ROWS 5
#define NUM_COLS 5

typedef struct {
  int numbers[NUM_ROWS][NUM_COLS];
  int marked[NUM_ROWS][NUM_COLS];
} BingoCard;

void printCard(BingoCard card) {
  for (int i = 0; i < NUM_ROWS; i++) {
    for (int j = 0; j < NUM_COLS; j++) {
      printf("%2d ", card.numbers[i][j]);
    }
    printf("\n");
  }
}

int checkCard(BingoCard card) {
  // Check rows
  for (int i = 0; i < NUM_ROWS; i++) {
    int count = 0;
    for (int j = 0; j < NUM_COLS; j++) {
      if (card.marked[i][j]) {
        count++;
      }
    }
    if (count == NUM_COLS) {
      return 1;
    }
  }

  // Check columns
  for (int j = 0; j < NUM_COLS; j++) {
    int count = 0;
    for (int i = 0; i < NUM_ROWS; i++) {
      if (card.marked[i][j]) {
        count++;
      }
    }
    if (count == NUM_ROWS) {
      return 1;
    }
  }

  // Check diagonals
  int count1 = 0;
  int count2 = 0;
  for (int i = 0; i < NUM_ROWS; i++) {
    if (card.marked[i][i]) {
      count1++;
    }
    if (card.marked[i][NUM_COLS - i - 1]) {
      count2++;
    }
  }
  if (count1 == NUM_ROWS || count2 == NUM_ROWS) {
    return 1;
  }

  return 0;
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Create the bingo cards
  BingoCard cards[NUM_CARDS];
  for (int i = 0; i < NUM_CARDS; i++) {
    // Create a new card
    BingoCard card;

    // Fill the card with random numbers
    for (int j = 0; j < NUM_ROWS; j++) {
      for (int k = 0; k < NUM_COLS; k++) {
        int number;
        do {
          number = rand() % NUM_BALLS + 1;
        } while (card.numbers[j][k] == number);
        card.numbers[j][k] = number;
      }
    }

    // Print the card
    printf("Card %d:\n", i + 1);
    printCard(card);

    // Save the card
    cards[i] = card;
  }

  // Draw the numbers
  int numbers[NUM_BALLS];
  for (int i = 0; i < NUM_BALLS; i++) {
    int number;
    do {
      number = rand() % NUM_BALLS + 1;
    } while (numbers[number - 1] != 0);
    numbers[number - 1] = 1;

    // Mark the numbers on the cards
    for (int j = 0; j < NUM_CARDS; j++) {
      for (int k = 0; k < NUM_ROWS; k++) {
        for (int l = 0; l < NUM_COLS; l++) {
          if (cards[j].numbers[k][l] == number) {
            cards[j].marked[k][l] = 1;
          }
        }
      }
    }

    // Check if any of the cards have won
    for (int j = 0; j < NUM_CARDS; j++) {
      if (checkCard(cards[j])) {
        printf("Card %d has won!\n", j + 1);
        return 0;
      }
    }
  }

  // No winners
  printf("No winners.\n");
  return 0;
}