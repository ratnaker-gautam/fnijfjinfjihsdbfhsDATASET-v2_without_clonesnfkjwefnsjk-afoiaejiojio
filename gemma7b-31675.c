//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 20

typedef struct BingoCard {
  int numbers[MAX_NUM];
  int mark[MAX_NUM];
  int win_status;
} BingoCard;

BingoCard create_bingo_card() {
  BingoCard card;
  card.win_status = 0;
  for (int i = 0; i < MAX_NUM; i++) {
    card.numbers[i] = 0;
    card.mark[i] = 0;
  }
  return card;
}

void print_bingo_card(BingoCard card) {
  printf("Bingo Card:\n");
  for (int i = 0; i < MAX_NUM; i++) {
    printf("%d ", card.numbers[i]);
    if (i % 5 == 4) {
      printf("\n");
    }
  }
  printf("\n");
}

void mark_bingo_card(BingoCard card, int number) {
  for (int i = 0; i < MAX_NUM; i++) {
    if (card.numbers[i] == number) {
      card.mark[i] = 1;
    }
  }
}

int check_bingo(BingoCard card) {
  // Check rows
  for (int i = 0; i < MAX_NUM / 5; i++) {
    if (card.mark[i * 5] && card.mark[i * 5 + 1] && card.mark[i * 5 + 2] && card.mark[i * 5 + 3] && card.mark[i * 5 + 4] == 1) {
      return 1;
    }
  }

  // Check columns
  for (int i = 0; i < MAX_NUM; i++) {
    if (card.mark[i] && card.mark[i + 5] && card.mark[i + 10] && card.mark[i + 15] && card.mark[i + 20] == 1) {
      return 1;
    }
  }

  // Check diagonals
  if (card.mark[0] && card.mark[6] && card.mark[12] && card.mark[18] && card.mark[10] == 1) {
    return 1;
  }

  return 0;
}

int main() {
  // Create a bingo card
  BingoCard card = create_bingo_card();

  // Print the bingo card
  print_bingo_card(card);

  // Mark the bingo card
  mark_bingo_card(card, 12);
  mark_bingo_card(card, 15);
  mark_bingo_card(card, 18);

  // Print the bingo card after marking
  print_bingo_card(card);

  // Check if the bingo card has won
  if (check_bingo(card)) {
    printf("You have won!");
  } else {
    printf("You have not won.");
  }

  return 0;
}