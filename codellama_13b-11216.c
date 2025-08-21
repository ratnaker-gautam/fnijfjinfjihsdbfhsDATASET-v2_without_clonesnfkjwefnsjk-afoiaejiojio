//Code Llama-13B DATASET v1.0 Category: Bingo Simulator ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define BINGO_BOARD_SIZE 5
#define BINGO_BOARD_ELEMENTS 25
#define BINGO_CARD_SIZE 5
#define BINGO_CARD_ELEMENTS 25

typedef struct {
  int row;
  int col;
  char value;
} bingo_board_element;

typedef struct {
  bingo_board_element elements[BINGO_BOARD_ELEMENTS];
} bingo_board;

typedef struct {
  char elements[BINGO_CARD_ELEMENTS];
} bingo_card;

void print_bingo_board(bingo_board *board) {
  for (int i = 0; i < BINGO_BOARD_SIZE; i++) {
    for (int j = 0; j < BINGO_BOARD_SIZE; j++) {
      printf("%c ", board->elements[i * BINGO_BOARD_SIZE + j].value);
    }
    printf("\n");
  }
}

void print_bingo_card(bingo_card *card) {
  for (int i = 0; i < BINGO_CARD_SIZE; i++) {
    for (int j = 0; j < BINGO_CARD_SIZE; j++) {
      printf("%c ", card->elements[i * BINGO_CARD_SIZE + j]);
    }
    printf("\n");
  }
}

void draw_bingo_numbers(bingo_board *board, bingo_card *card) {
  for (int i = 0; i < BINGO_BOARD_ELEMENTS; i++) {
    int random_number = rand() % 26;
    board->elements[i].value = (char)('A' + random_number);
    card->elements[i] = board->elements[i].value;
  }
}

void check_bingo(bingo_board *board, bingo_card *card) {
  for (int i = 0; i < BINGO_BOARD_ELEMENTS; i++) {
    if (board->elements[i].value == card->elements[i]) {
      card->elements[i] = 0;
    }
  }
}

int main() {
  srand(time(NULL));

  bingo_board board;
  bingo_card card;

  draw_bingo_numbers(&board, &card);
  print_bingo_board(&board);
  print_bingo_card(&card);

  check_bingo(&board, &card);

  return 0;
}