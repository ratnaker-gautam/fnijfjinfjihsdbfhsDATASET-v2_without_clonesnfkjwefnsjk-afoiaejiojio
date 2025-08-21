//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM_BINGO_CARDS 10

typedef struct BingoCard {
  int numbers[5][5];
  int winning_numbers[5];
  int is_winner;
} BingoCard;

void initialize_bingo_card(BingoCard *card) {
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      card->numbers[i][j] = 0;
    }
  }

  card->winning_numbers[0] = 0;
  card->winning_numbers[1] = 0;
  card->winning_numbers[2] = 0;
  card->winning_numbers[3] = 0;
  card->winning_numbers[4] = 0;
  card->is_winner = 0;
}

void generate_bingo_card(BingoCard *card) {
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      card->numbers[i][j] = rand() % 90 + 1;
    }
  }
}

void mark_bingo_card(BingoCard *card, int number) {
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      if (card->numbers[i][j] == number) {
        card->numbers[i][j] = -1;
      }
    }
  }
}

int check_bingo_card(BingoCard *card) {
  for (int i = 0; i < 5; i++) {
    if (card->winning_numbers[i] == 5) {
      return 1;
    }
  }

  return 0;
}

int main() {
  BingoCard cards[MAX_NUM_BINGO_CARDS];

  for (int i = 0; i < MAX_NUM_BINGO_CARDS; i++) {
    initialize_bingo_card(&cards[i]);
    generate_bingo_card(&cards[i]);
  }

  // Draw numbers
  for (int i = 0; i < 20; i++) {
    int number = rand() % 90 + 1;
    for (int j = 0; j < MAX_NUM_BINGO_CARDS; j++) {
      mark_bingo_card(&cards[j], number);
    }
  }

  // Check for winners
  for (int i = 0; i < MAX_NUM_BINGO_CARDS; i++) {
    if (check_bingo_card(&cards[i])) {
      printf("Winner: %d\n", i);
    }
  }

  return 0;
}