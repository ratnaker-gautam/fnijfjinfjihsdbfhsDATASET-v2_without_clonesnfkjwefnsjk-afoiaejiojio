//GEMINI-pro DATASET v1.0 Category: Percolation Simulator ; Style: retro
// "Liquid Bridge" Percolation Simulator
// by @dan_spy_ (c) 2022

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

enum cell_t { CELL_EMPTY, CELL_FILLED };
typedef enum cell_t cell;  // concise!

#define BOARD_SIZE 10  // square grid of this size...
#define SLEEP_TIME 10  // milliseconds to sleep between steps

const char* border = "+";
const char* hcell = "-";
const char* vcell = "|";
const char* cell_chrs[] = { " ", "#" };

int board[BOARD_SIZE][BOARD_SIZE];

void clear_board() {
  int i, j;
  for (i = 0; i < BOARD_SIZE; i++) {
    for (j = 0; j < BOARD_SIZE; j++) {
      board[i][j] = CELL_EMPTY;
    }
  }
}

void display_board() {
  int i, j;
  printf("\n");
  for (i = 0; i < BOARD_SIZE; i++) {
    printf("%s", border);
  }
  printf("%s\n", border);
  for (i = 0; i < BOARD_SIZE; i++) {
    printf("%s", vcell);
    for (j = 0; j < BOARD_SIZE; j++) {
      printf("%s", cell_chrs[board[i][j]]);
    }
    printf("%s\n", vcell);
  }
  for (i = 0; i < BOARD_SIZE; i++) {
    printf("%s", border);
  }
  printf("%s\n", border);
}

void fill_site(int i, int j) {
  if (i < 0 || i >= BOARD_SIZE || j < 0 || j >= BOARD_SIZE) {
    return;
  }
  if (board[i][j] != CELL_EMPTY) {
    return;
  }
  board[i][j] = CELL_FILLED;
}

void do_step() {
  int i, j;

  // fill random site(s)
  for (i = 0; i < BOARD_SIZE; i++) {
    for (j = 0; j < BOARD_SIZE; j++) {
      if (rand() % 100 < 20) {
        fill_site(i, j);
      }
    }
  }

  // spread liquid
  for (i = 0; i < BOARD_SIZE; i++) {
    for (j = 0; j < BOARD_SIZE; j++) {
      if (board[i][j] == CELL_FILLED) {
        fill_site(i - 1, j);
        fill_site(i + 1, j);
        fill_site(i, j - 1);
        fill_site(i, j + 1);
      }
    }
  }

  // display
  display_board();

  // wait
  usleep(SLEEP_TIME * 1000);  // microseconds to milliseconds
}

int main() {
  int i;

  srand(time(NULL));
  clear_board();

  // loop forever (or until percolation)
  while (1) {
    do_step();
  }

  return 0;
}