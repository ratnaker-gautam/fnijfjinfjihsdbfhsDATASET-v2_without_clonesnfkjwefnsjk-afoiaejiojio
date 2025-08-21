//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: standalone
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

#define NUM_BALLS 75
#define NUM_CARDS 100
#define NUM_ROWS 5
#define NUM_COLS 5

typedef struct {
  int numbers[NUM_ROWS][NUM_COLS];
  int marked[NUM_ROWS][NUM_COLS];
} card;

typedef struct {
  int balls[NUM_BALLS];
  int drawn[NUM_BALLS];
} bingo;

void init_bingo(bingo *b) {
  for (int i = 0; i < NUM_BALLS; i++) {
    b->balls[i] = i + 1;
    b->drawn[i] = 0;
  }
}

void init_card(card *c) {
  for (int i = 0; i < NUM_ROWS; i++) {
    for (int j = 0; j < NUM_COLS; j++) {
      c->numbers[i][j] = 0;
      c->marked[i][j] = 0;
    }
  }
}

void generate_card(card *c) {
  int numbers[NUM_BALLS];
  for (int i = 0; i < NUM_BALLS; i++) {
    numbers[i] = i + 1;
  }

  for (int i = 0; i < NUM_ROWS; i++) {
    for (int j = 0; j < NUM_COLS; j++) {
      int index = rand() % (NUM_BALLS - i * NUM_COLS - j);
      c->numbers[i][j] = numbers[index];
      for (int k = index; k < NUM_BALLS - i * NUM_COLS - j - 1; k++) {
        numbers[k] = numbers[k + 1];
      }
    }
  }
}

void draw_ball(bingo *b) {
  int index = rand() % NUM_BALLS;
  while (b->drawn[index]) {
    index = rand() % NUM_BALLS;
  }
  b->drawn[index] = 1;
}

int check_card(card *c, int ball) {
  for (int i = 0; i < NUM_ROWS; i++) {
    for (int j = 0; j < NUM_COLS; j++) {
      if (c->numbers[i][j] == ball) {
        c->marked[i][j] = 1;
        return 1;
      }
    }
  }
  return 0;
}

int check_bingo(card *c) {
  for (int i = 0; i < NUM_ROWS; i++) {
    int row = 1;
    int col = 1;
    for (int j = 0; j < NUM_COLS; j++) {
      row &= c->marked[i][j];
      col &= c->marked[j][i];
    }
    if (row || col) {
      return 1;
    }
  }
  return 0;
}

void print_card(card *c) {
  for (int i = 0; i < NUM_ROWS; i++) {
    for (int j = 0; j < NUM_COLS; j++) {
      printf("%2d ", c->numbers[i][j]);
    }
    printf("\n");
  }
  printf("\n");
}

int main() {
  srand(time(NULL));

  bingo b;
  init_bingo(&b);

  card cards[NUM_CARDS];
  for (int i = 0; i < NUM_CARDS; i++) {
    init_card(&cards[i]);
    generate_card(&cards[i]);
  }

  int drawn = 0;
  int winner = -1;
  while (drawn < NUM_BALLS && winner == -1) {
    draw_ball(&b);
    drawn++;

    for (int i = 0; i < NUM_CARDS; i++) {
      if (check_card(&cards[i], b.balls[drawn - 1])) {
        if (check_bingo(&cards[i])) {
          winner = i;
          break;
        }
      }
    }
  }

  if (winner != -1) {
    printf("Card %d won after %d balls were drawn:\n", winner + 1, drawn);
    print_card(&cards[winner]);
  } else {
    printf("No winner after %d balls were drawn.\n", NUM_BALLS);
  }

  return 0;
}