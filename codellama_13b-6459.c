//Code Llama-13B DATASET v1.0 Category: Bingo Simulator ; Style: genius
// Bingo Simulator
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_BINGO_CARDS 5
#define MAX_BINGO_NUMBERS 25
#define MAX_BINGO_NUMBER_DIGITS 2
#define MAX_BINGO_CARD_DIGITS 5

// Structure to represent a Bingo card
typedef struct {
  int numbers[MAX_BINGO_CARD_DIGITS];
  int num_numbers;
  bool marked[MAX_BINGO_CARD_DIGITS];
} BingoCard;

// Function to generate a random number between 1 and 75
int generate_random_number() {
  return rand() % 75 + 1;
}

// Function to create a Bingo card
void create_bingo_card(BingoCard *card) {
  int i;
  card->num_numbers = 0;
  for (i = 0; i < MAX_BINGO_CARD_DIGITS; i++) {
    card->numbers[i] = generate_random_number();
    card->marked[i] = false;
    card->num_numbers++;
  }
}

// Function to mark a number on a Bingo card
void mark_number(BingoCard *card, int number) {
  int i;
  for (i = 0; i < card->num_numbers; i++) {
    if (card->numbers[i] == number) {
      card->marked[i] = true;
      break;
    }
  }
}

// Function to check if a Bingo card has won
bool check_bingo(BingoCard *card) {
  int i, j, k;
  bool row[MAX_BINGO_CARD_DIGITS], col[MAX_BINGO_CARD_DIGITS];

  // Check rows
  for (i = 0; i < MAX_BINGO_CARD_DIGITS; i++) {
    for (j = 0; j < MAX_BINGO_CARD_DIGITS; j++) {
      row[j] = card->marked[i * MAX_BINGO_CARD_DIGITS + j];
    }
    for (k = 0; k < MAX_BINGO_CARD_DIGITS; k++) {
      if (!row[k]) {
        break;
      }
    }
    if (k == MAX_BINGO_CARD_DIGITS) {
      return true;
    }
  }

  // Check columns
  for (i = 0; i < MAX_BINGO_CARD_DIGITS; i++) {
    for (j = 0; j < MAX_BINGO_CARD_DIGITS; j++) {
      col[j] = card->marked[j * MAX_BINGO_CARD_DIGITS + i];
    }
    for (k = 0; k < MAX_BINGO_CARD_DIGITS; k++) {
      if (!col[k]) {
        break;
      }
    }
    if (k == MAX_BINGO_CARD_DIGITS) {
      return true;
    }
  }

  return false;
}

int main() {
  // Initialize random number generator
  srand(time(NULL));

  // Create Bingo cards
  BingoCard cards[MAX_BINGO_CARDS];
  int i, j;
  for (i = 0; i < MAX_BINGO_CARDS; i++) {
    create_bingo_card(&cards[i]);
  }

  // Draw numbers
  int numbers[MAX_BINGO_NUMBERS];
  int num_numbers = 0;
  while (num_numbers < MAX_BINGO_NUMBERS) {
    int number = generate_random_number();
    bool found = false;
    for (i = 0; i < num_numbers; i++) {
      if (numbers[i] == number) {
        found = true;
        break;
      }
    }
    if (!found) {
      numbers[num_numbers++] = number;
    }
  }

  // Mark numbers on cards
  for (i = 0; i < MAX_BINGO_CARDS; i++) {
    for (j = 0; j < MAX_BINGO_NUMBERS; j++) {
      mark_number(&cards[i], numbers[j]);
    }
  }

  // Check if anyone has won
  bool won = false;
  for (i = 0; i < MAX_BINGO_CARDS; i++) {
    if (check_bingo(&cards[i])) {
      printf("Card %d has won!\n", i);
      won = true;
      break;
    }
  }

  // Print cards
  if (!won) {
    printf("No one has won yet.\n");
  }
  for (i = 0; i < MAX_BINGO_CARDS; i++) {
    printf("Card %d: ", i);
    for (j = 0; j < MAX_BINGO_CARD_DIGITS; j++) {
      printf("%d ", cards[i].numbers[j]);
    }
    printf("\n");
  }

  return 0;
}