//GEMINI-pro DATASET v1.0 Category: Memory Game ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define PARANOIA 10

typedef struct {
  int value;
  unsigned int revealed:1;
  unsigned int matched:1;
} card_t;

card_t deck[PARANOIA][PARANOIA];

void shuffle_deck() {
  int i, j, k;
  card_t temp;

  srand(time(NULL));

  for (i = 0; i < PARANOIA; i++) {
    for (j = 0; j < PARANOIA; j++) {
      deck[i][j].value = rand() % 255;
      deck[i][j].revealed = 0;
      deck[i][j].matched = 0;
    }
  }

  for (i = 0; i < PARANOIA; i++) {
    for (j = 0; j < PARANOIA; j++) {
      k = rand() % PARANOIA;
      temp = deck[i][j];
      deck[i][j] = deck[k][j];
      deck[k][j] = temp;
    }
  }
}

void reveal_card(int x, int y) {
  if (x >= 0 && x < PARANOIA && y >= 0 && y < PARANOIA) {
    deck[x][y].revealed = 1;
  }
}

int check_match(int x1, int y1, int x2, int y2) {
  if (x1 >= 0 && x1 < PARANOIA && y1 >= 0 && y1 < PARANOIA &&
      x2 >= 0 && x2 < PARANOIA && y2 >= 0 && y2 < PARANOIA) {
    if (deck[x1][y1].value == deck[x2][y2].value) {
      deck[x1][y1].matched = 1;
      deck[x2][y2].matched = 1;
      return 1;
    }
  }

  return 0;
}

int check_win() {
  int i, j;

  for (i = 0; i < PARANOIA; i++) {
    for (j = 0; j < PARANOIA; j++) {
      if (!deck[i][j].matched) {
        return 0;
      }
    }
  }

  return 1;
}

int main() {
  int x1, y1, x2, y2;

  shuffle_deck();

  while (!check_win()) {
    printf("Select two cards:\n");
    scanf("%d %d %d %d", &x1, &y1, &x2, &y2);

    reveal_card(x1, y1);
    reveal_card(x2, y2);

    if (check_match(x1, y1, x2, y2)) {
      printf("Match found!\n");
    } else {
      printf("No match found.\n");
    }
  }

  printf("Congratulations! You win!\n");

  return 0;
}