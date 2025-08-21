//Code Llama-13B DATASET v1.0 Category: Bingo Simulator ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_CARDS 5
#define MAX_NUMBERS 15
#define MAX_COLUMNS 5
#define MAX_ROWS 3

typedef struct {
  int card[MAX_NUMBERS];
  int marked[MAX_NUMBERS];
} Card;

typedef struct {
  Card cards[MAX_CARDS];
  int current_card;
  int current_number;
} BingoSimulator;

void init_bingo_simulator(BingoSimulator* simulator) {
  // Initialize cards
  for (int i = 0; i < MAX_CARDS; i++) {
    for (int j = 0; j < MAX_NUMBERS; j++) {
      simulator->cards[i].card[j] = 0;
      simulator->cards[i].marked[j] = 0;
    }
  }

  // Initialize current card and number
  simulator->current_card = 0;
  simulator->current_number = 0;
}

void add_number(BingoSimulator* simulator, int number) {
  // Add number to current card
  simulator->cards[simulator->current_card].card[simulator->current_number] = number;

  // Increment current number
  simulator->current_number++;

  // If all numbers have been added, go to next card
  if (simulator->current_number == MAX_NUMBERS) {
    simulator->current_card++;
    simulator->current_number = 0;
  }
}

void mark_number(BingoSimulator* simulator, int number) {
  // Mark number on all cards
  for (int i = 0; i < MAX_CARDS; i++) {
    for (int j = 0; j < MAX_NUMBERS; j++) {
      if (simulator->cards[i].card[j] == number) {
        simulator->cards[i].marked[j] = 1;
      }
    }
  }
}

void check_bingo(BingoSimulator* simulator) {
  // Check for bingo on all cards
  for (int i = 0; i < MAX_CARDS; i++) {
    int is_bingo = 1;

    // Check rows
    for (int j = 0; j < MAX_ROWS; j++) {
      int marked_count = 0;

      for (int k = 0; k < MAX_COLUMNS; k++) {
        if (simulator->cards[i].marked[j * MAX_COLUMNS + k]) {
          marked_count++;
        }
      }

      if (marked_count < MAX_COLUMNS) {
        is_bingo = 0;
        break;
      }
    }

    // Check columns
    for (int j = 0; j < MAX_COLUMNS; j++) {
      int marked_count = 0;

      for (int k = 0; k < MAX_ROWS; k++) {
        if (simulator->cards[i].marked[k * MAX_COLUMNS + j]) {
          marked_count++;
        }
      }

      if (marked_count < MAX_ROWS) {
        is_bingo = 0;
        break;
      }
    }

    // Check diagonal
    if (simulator->cards[i].marked[0] && simulator->cards[i].marked[MAX_COLUMNS + 1] &&
        simulator->cards[i].marked[MAX_COLUMNS * 2 + 2] && simulator->cards[i].marked[MAX_COLUMNS * 3 + 3]) {
      is_bingo = 0;
    }

    // Check other diagonal
    if (simulator->cards[i].marked[MAX_COLUMNS - 1] && simulator->cards[i].marked[MAX_COLUMNS * 2 - 1] &&
        simulator->cards[i].marked[MAX_COLUMNS * 3 - 1]) {
      is_bingo = 0;
    }

    // If bingo, print message
    if (is_bingo) {
      printf("BINGO!\n");
    }
  }
}

int main() {
  // Initialize simulator
  BingoSimulator simulator;
  init_bingo_simulator(&simulator);

  // Add numbers to cards
  for (int i = 1; i <= MAX_NUMBERS; i++) {
    add_number(&simulator, i);
  }

  // Mark number
  mark_number(&simulator, 10);

  // Check for bingo
  check_bingo(&simulator);

  return 0;
}