//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 20
#define PACMAN_SIZE 5

typedef struct PacmanState {
  int x, y;
  int direction;
  int score;
} PacmanState;

PacmanState pacman;

void drawBoard(PacmanState *state) {
  for (int y = 0; y < BOARD_SIZE; y++) {
    for (int x = 0; x < BOARD_SIZE; x++) {
      if (x == state->x && y == state->y) {
        printf("O ");
      } else if (x == 0 && y == 0) {
        printf("A ");
      } else {
        printf(". ");
      }
    }
    printf("\n");
  }
}

void updatePacman(PacmanState *state) {
  switch (state->direction) {
    case 0:
      state->x--;
      break;
    case 1:
      state->x++;
      break;
    case 2:
      state->y--;
      break;
    case 3:
      state->y++;
      break;
  }

  if (state->x < 0) {
    state->direction = 1;
  } else if (state->x >= BOARD_SIZE - 1) {
    state->direction = 0;
  }

  if (state->y < 0) {
    state->direction = 3;
  } else if (state->y >= BOARD_SIZE - 1) {
    state->direction = 2;
  }
}

int main() {
  pacman.x = 5;
  pacman.y = 5;
  pacman.direction = 0;
  pacman.score = 0;

  while (1) {
    drawBoard(&pacman);
    updatePacman(&pacman);
    printf("Score: %d\n", pacman.score);

    if (pacman.score >= 10) {
      break;
    }
  }

  printf("Game Over!\n");

  return 0;
}