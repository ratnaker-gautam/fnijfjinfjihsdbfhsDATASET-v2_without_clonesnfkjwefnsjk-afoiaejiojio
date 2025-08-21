//Code Llama-13B DATASET v1.0 Category: Bingo Simulator ; Style: Claude Shannon
// Bingo Simulator
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// Constants
#define NUM_BINGO_CARDS 5
#define NUM_BINGO_NUMBERS 25
#define NUM_BINGO_COLUMNS 5

// Types
typedef struct {
  int numbers[NUM_BINGO_COLUMNS][NUM_BINGO_NUMBERS];
} BingoCard;

// Functions
void generate_bingo_numbers(int numbers[NUM_BINGO_NUMBERS]);
void generate_bingo_cards(BingoCard cards[NUM_BINGO_CARDS]);
void print_bingo_cards(BingoCard cards[NUM_BINGO_CARDS]);
void mark_bingo_cards(BingoCard cards[NUM_BINGO_CARDS], int number);
void check_bingo(BingoCard cards[NUM_BINGO_CARDS]);

int main() {
  // Generate bingo numbers
  int bingo_numbers[NUM_BINGO_NUMBERS];
  generate_bingo_numbers(bingo_numbers);

  // Generate bingo cards
  BingoCard bingo_cards[NUM_BINGO_CARDS];
  generate_bingo_cards(bingo_cards);

  // Print bingo cards
  print_bingo_cards(bingo_cards);

  // Play bingo
  int number;
  while (scanf("%d", &number) == 1) {
    // Mark bingo cards
    mark_bingo_cards(bingo_cards, number);

    // Check for bingo
    check_bingo(bingo_cards);
  }

  return 0;
}

void generate_bingo_numbers(int numbers[NUM_BINGO_NUMBERS]) {
  srand(time(NULL));
  for (int i = 0; i < NUM_BINGO_NUMBERS; i++) {
    numbers[i] = rand() % 25 + 1;
  }
}

void generate_bingo_cards(BingoCard cards[NUM_BINGO_CARDS]) {
  for (int i = 0; i < NUM_BINGO_CARDS; i++) {
    for (int j = 0; j < NUM_BINGO_COLUMNS; j++) {
      for (int k = 0; k < NUM_BINGO_NUMBERS; k++) {
        cards[i].numbers[j][k] = rand() % 25 + 1;
      }
    }
  }
}

void print_bingo_cards(BingoCard cards[NUM_BINGO_CARDS]) {
  for (int i = 0; i < NUM_BINGO_CARDS; i++) {
    for (int j = 0; j < NUM_BINGO_COLUMNS; j++) {
      for (int k = 0; k < NUM_BINGO_NUMBERS; k++) {
        printf("%d ", cards[i].numbers[j][k]);
      }
      printf("\n");
    }
    printf("\n");
  }
}

void mark_bingo_cards(BingoCard cards[NUM_BINGO_CARDS], int number) {
  for (int i = 0; i < NUM_BINGO_CARDS; i++) {
    for (int j = 0; j < NUM_BINGO_COLUMNS; j++) {
      for (int k = 0; k < NUM_BINGO_NUMBERS; k++) {
        if (cards[i].numbers[j][k] == number) {
          cards[i].numbers[j][k] = -1;
        }
      }
    }
  }
}

void check_bingo(BingoCard cards[NUM_BINGO_CARDS]) {
  for (int i = 0; i < NUM_BINGO_CARDS; i++) {
    for (int j = 0; j < NUM_BINGO_COLUMNS; j++) {
      int bingo = 1;
      for (int k = 0; k < NUM_BINGO_NUMBERS; k++) {
        if (cards[i].numbers[j][k] != -1) {
          bingo = 0;
          break;
        }
      }
      if (bingo) {
        printf("Bingo! Card %d\n", i);
        return;
      }
    }
  }
}