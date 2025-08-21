//Code Llama-13B DATASET v1.0 Category: Bingo Simulator ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_BINGO_CARDS 10
#define MAX_BINGO_NUMBERS 25

typedef struct {
  int numbers[MAX_BINGO_NUMBERS];
  int marked[MAX_BINGO_NUMBERS];
} BingoCard;

void generate_bingo_cards(BingoCard cards[], int num_cards) {
  int i, j;
  for (i = 0; i < num_cards; i++) {
    for (j = 0; j < MAX_BINGO_NUMBERS; j++) {
      cards[i].numbers[j] = rand() % 75 + 1;
      cards[i].marked[j] = 0;
    }
  }
}

void print_bingo_cards(BingoCard cards[], int num_cards) {
  int i, j;
  for (i = 0; i < num_cards; i++) {
    for (j = 0; j < MAX_BINGO_NUMBERS; j++) {
      printf("%d ", cards[i].numbers[j]);
      if (j % 5 == 4) {
        printf("\n");
      }
    }
    printf("\n");
  }
}

void mark_number(BingoCard *card, int number) {
  int i;
  for (i = 0; i < MAX_BINGO_NUMBERS; i++) {
    if (card->numbers[i] == number) {
      card->marked[i] = 1;
      break;
    }
  }
}

int check_bingo(BingoCard *card) {
  int i, j;
  for (i = 0; i < 5; i++) {
    for (j = 0; j < 5; j++) {
      if (!card->marked[i * 5 + j]) {
        break;
      }
    }
    if (j == 5) {
      return 1;
    }
  }
  return 0;
}

int main() {
  srand(time(NULL));

  BingoCard cards[MAX_BINGO_CARDS];
  generate_bingo_cards(cards, MAX_BINGO_CARDS);

  print_bingo_cards(cards, MAX_BINGO_CARDS);

  int i, number;
  for (i = 0; i < MAX_BINGO_NUMBERS; i++) {
    number = rand() % 75 + 1;
    printf("Number %d\n", number);
    mark_number(cards, number);
    print_bingo_cards(cards, MAX_BINGO_CARDS);
    if (check_bingo(cards)) {
      printf("Bingo! Player %d wins!\n", i + 1);
      break;
    }
  }

  return 0;
}