//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct BingoCard {
  int numbers[5][5];
  int cards_won;
} BingoCard;

void generate_bingo_card(BingoCard *card) {
  time_t t = time(NULL);
  srand(t);

  for (int r = 0; r < 5; r++) {
    for (int c = 0; c < 5; c++) {
      card->numbers[r][c] = rand() % 90 + 1;
    }
  }

  card->cards_won = 0;
}

void check_bingo(BingoCard *card) {
  for (int r = 0; r < 5; r++) {
    for (int c = 0; c < 5; c++) {
      if (card->numbers[r][c] == card->numbers[r][0]) {
        card->cards_won++;
      }
    }
  }
}

int main() {
  BingoCard my_card;
  generate_bingo_card(&my_card);

  printf("My bingo card:\n");
  for (int r = 0; r < 5; r++) {
    for (int c = 0; c < 5; c++) {
      printf("%d ", my_card.numbers[r][c]);
    }
    printf("\n");
  }

  check_bingo(&my_card);

  printf("Number of cards won: %d\n", my_card.cards_won);

  return 0;
}