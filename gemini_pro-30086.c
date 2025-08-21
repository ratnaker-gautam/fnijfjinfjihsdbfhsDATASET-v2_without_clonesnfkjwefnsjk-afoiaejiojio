//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/* Donald Knuth's Bingo Simulator */

/* Constants */
#define BOARD_WIDTH 5
#define BOARD_HEIGHT 5
#define NUM_BALLS 75

/* Data structures */
typedef struct {
  int numbers[BOARD_WIDTH * BOARD_HEIGHT];
  int marked[BOARD_WIDTH * BOARD_HEIGHT];
} board;

/* Function prototypes */
void init_board(board *b);
void print_board(board *b);
int draw_ball();
int check_board(board *b);

/* Main function */
int main() {
  /* Initialize the random number generator */
  srand(time(NULL));

  /* Create the bingo board */
  board b;
  init_board(&b);

  /* Print the bingo board */
  print_board(&b);

  /* Draw balls until someone wins */
  int ball;
  while ((ball = draw_ball()) != -1) {
    /* Mark the ball on the board */
    int i;
    for (i = 0; i < BOARD_WIDTH * BOARD_HEIGHT; i++) {
      if (b.numbers[i] == ball) {
        b.marked[i] = 1;
      }
    }

    /* Check if the board has won */
    int win = check_board(&b);
    if (win) {
      printf("You win!\n");
      break;
    }

    /* Print the updated bingo board */
    print_board(&b);
  }

  /* If we drew all the balls without winning, then nobody won */
  if (ball == -1) {
    printf("Nobody wins!\n");
  }

  return 0;
}

/* Initializes the bingo board */
void init_board(board *b) {
  int i;
  for (i = 0; i < BOARD_WIDTH * BOARD_HEIGHT; i++) {
    b->numbers[i] = i + 1;
    b->marked[i] = 0;
  }
}

/* Prints the bingo board */
void print_board(board *b) {
  int i;
  for (i = 0; i < BOARD_WIDTH * BOARD_HEIGHT; i++) {
    if (i % BOARD_WIDTH == 0) {
      printf("\n");
    }
    if (b->marked[i]) {
      printf("%2d*", b->numbers[i]);
    } else {
      printf("%2d ", b->numbers[i]);
    }
  }
  printf("\n");
}

/* Draws a random ball */
int draw_ball() {
  return rand() % NUM_BALLS + 1;
}

/* Checks if the board has won */
int check_board(board *b) {
  int i;

  /* Check rows */
  for (i = 0; i < BOARD_WIDTH; i++) {
    int j;
    int win = 1;
    for (j = 0; j < BOARD_HEIGHT; j++) {
      win &= b->marked[i * BOARD_WIDTH + j];
    }
    if (win) {
      return 1;
    }
  }

  /* Check columns */
  for (i = 0; i < BOARD_HEIGHT; i++) {
    int j;
    int win = 1;
    for (j = 0; j < BOARD_WIDTH; j++) {
      win &= b->marked[i + j * BOARD_WIDTH];
    }
    if (win) {
      return 1;
    }
  }

  /* Check diagonals */
  int win = 1;
  for (i = 0; i < BOARD_WIDTH; i++) {
    win &= b->marked[i * BOARD_WIDTH + i];
  }
  if (win) {
    return 1;
  }

  win = 1;
  for (i = 0; i < BOARD_WIDTH; i++) {
    win &= b->marked[i * BOARD_WIDTH + BOARD_WIDTH - 1 - i];
  }
  if (win) {
    return 1;
  }

  /* No win yet */
  return 0;
}