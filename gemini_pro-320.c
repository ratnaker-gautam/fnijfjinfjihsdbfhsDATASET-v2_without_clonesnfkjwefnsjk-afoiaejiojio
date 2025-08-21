//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 5
#define NUM_DRAWS 75

typedef struct {
  int grid[GRID_SIZE][GRID_SIZE];
  int drawn_numbers[NUM_DRAWS];
  int num_drawn;
  int num_marked;
  int won;
} bingo_card;

void print_card(bingo_card *card) {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      printf("%2d ", card->grid[i][j]);
    }
    printf("\n");
  }
}

void mark_number(bingo_card *card, int number) {
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      if (card->grid[i][j] == number) {
        card->grid[i][j] = -1;
        card->num_marked++;
      }
    }
  }
}

int check_win(bingo_card *card) {
  int won = 0;
  // check rows
  for (int i = 0; i < GRID_SIZE; i++) {
    int all_marked = 1;
    for (int j = 0; j < GRID_SIZE; j++) {
      if (card->grid[i][j] != -1) {
        all_marked = 0;
        break;
      }
    }
    if (all_marked) {
      won = 1;
      break;
    }
  }

  // check columns
  for (int j = 0; j < GRID_SIZE; j++) {
    int all_marked = 1;
    for (int i = 0; i < GRID_SIZE; i++) {
      if (card->grid[i][j] != -1) {
        all_marked = 0;
        break;
      }
    }
    if (all_marked) {
      won = 1;
      break;
    }
  }

  // check diagonals
  int all_marked = 1;
  for (int i = 0; i < GRID_SIZE; i++) {
    if (card->grid[i][i] != -1) {
      all_marked = 0;
      break;
    }
  }
  if (all_marked) {
    won = 1;
  }

  all_marked = 1;
  for (int i = 0; i < GRID_SIZE; i++) {
    if (card->grid[i][GRID_SIZE - 1 - i] != -1) {
      all_marked = 0;
      break;
    }
  }
  if (all_marked) {
    won = 1;
  }

  return won;
}

int main() {
  // seed the random number generator
  srand(time(NULL));

  // create a bingo card
  bingo_card card;

  // fill the bingo card with random numbers
  for (int i = 0; i < GRID_SIZE; i++) {
    for (int j = 0; j < GRID_SIZE; j++) {
      card.grid[i][j] = rand() % 90 + 1;
    }
  }

  // print the bingo card
  printf("Your bingo card:\n");
  print_card(&card);

  // draw numbers until someone wins
  int draw_num;
  int winner = 0;
  for (int i = 0; i < NUM_DRAWS; i++) {
    // draw a random number
    draw_num = rand() % 90 + 1;
    card.drawn_numbers[i] = draw_num;
    card.num_drawn++;

    // mark the number on the bingo card
    mark_number(&card, draw_num);

    // check if the player has won
    winner = check_win(&card);
    if (winner) {
      break;
    }
  }

  // print the winning numbers
  printf("\nWinning numbers:\n");
  for (int i = 0; i < card.num_drawn; i++) {
    printf("%2d ", card.drawn_numbers[i]);
  }
  printf("\n");

  // print the winning bingo card
  printf("\nWinning bingo card:\n");
  print_card(&card);

  return 0;
}