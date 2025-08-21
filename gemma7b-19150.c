//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>

#define MAX_BINGO_CARDS 10

typedef struct BingoCard {
  int numbers[5][5];
  int cards_won;
} BingoCard;

void initialize_bingo_card(BingoCard *card) {
  for (int r = 0; r < 5; r++) {
    for (int c = 0; c < 5; c++) {
      card->numbers[r][c] = 0;
    }
  }
  card->cards_won = 0;
}

void mark_bingo_card(BingoCard *card, int number) {
  for (int r = 0; r < 5; r++) {
    for (int c = 0; c < 5; c++) {
      if (card->numbers[r][c] == number) {
        card->numbers[r][c] = -1;
      }
    }
  }
}

int check_bingo_card(BingoCard *card) {
  // Check rows
  for (int r = 0; r < 5; r++) {
    if (card->numbers[r][0] == -1 && card->numbers[r][1] == -1 && card->numbers[r][2] == -1 && card->numbers[r][3] == -1 && card->numbers[r][4] == -1) {
      return 1;
    }
  }

  // Check columns
  for (int c = 0; c < 5; c++) {
    if (card->numbers[0][c] == -1 && card->numbers[1][c] == -1 && card->numbers[2][c] == -1 && card->numbers[3][c] == -1 && card->numbers[4][c] == -1) {
      return 1;
    }
  }

  // Check diagonals
  if (card->numbers[0][0] == -1 && card->numbers[1][1] == -1 && card->numbers[2][2] == -1 && card->numbers[3][3] == -1 && card->numbers[4][4] == -1) {
    return 1;
  }

  return 0;
}

int main() {
  BingoCard cards[MAX_BINGO_CARDS];

  // Initialize cards
  for (int i = 0; i < MAX_BINGO_CARDS; i++) {
    initialize_bingo_card(&cards[i]);
  }

  // Draw numbers
  for (int i = 0; i < 100; i++) {
    int number = rand() % 25 + 1;

    // Mark cards
    for (int j = 0; j < MAX_BINGO_CARDS; j++) {
      mark_bingo_card(&cards[j], number);
    }

    // Check if anyone won
    for (int j = 0; j < MAX_BINGO_CARDS; j++) {
      if (check_bingo_card(&cards[j])) {
        cards[j].cards_won++;
      }
    }
  }

  // Print winners
  for (int i = 0; i < MAX_BINGO_CARDS; i++) {
    if (cards[i].cards_won) {
      printf("Winner: %d\n", i);
    }
  }

  return 0;
}