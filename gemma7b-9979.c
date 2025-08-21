//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 10
#define PACMAN_SIZE 5

typedef struct Pacman {
  int x;
  int y;
  int direction;
} Pacman;

Pacman pacman;

void drawBoard(void) {
  for (int y = 0; y < BOARD_SIZE; y++) {
    for (int x = 0; x < BOARD_SIZE; x++) {
      if (x == pacman.x && y == pacman.y) {
        printf("O ");
      } else {
        printf(". ");
      }
    }
    printf("\n");
  }
}

void movePacman(void) {
  switch (pacman.direction) {
    case 0:
      pacman.x--;
      break;
    case 1:
      pacman.y++;
      break;
    case 2:
      pacman.x++;
      break;
    case 3:
      pacman.y--;
      break;
  }

  if (pacman.x < 0 || pacman.x >= BOARD_SIZE - PACMAN_SIZE) {
    pacman.direction = (pacman.direction + 1) % 4;
  }

  if (pacman.y < 0 || pacman.y >= BOARD_SIZE - PACMAN_SIZE) {
    pacman.direction = (pacman.direction + 1) % 4;
  }
}

int main(void) {
  time_t t = time(NULL);
  srand(t);

  pacman.x = rand() % BOARD_SIZE;
  pacman.y = rand() % BOARD_SIZE;
  pacman.direction = rand() % 4;

  while (1) {
    drawBoard();
    movePacman();
    sleep(0.1);
  }

  return 0;
}