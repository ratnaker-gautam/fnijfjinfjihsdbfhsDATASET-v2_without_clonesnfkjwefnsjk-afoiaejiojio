//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: funny
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 20
#define PACMAN_SIZE 5

typedef struct Pacman {
  int x, y;
  int direction;
  int speed;
} Pacman;

Pacman pacman;

void drawBoard() {
  for (int y = 0; y < BOARD_SIZE; y++) {
    for (int x = 0; x < BOARD_SIZE; x++) {
      if (x == pacman.x && y == pacman.y) {
        printf("O");
      } else if (x % 2 == 0 && y % 2 == 0) {
        printf("#");
      } else {
        printf(".");
      }
    }
    printf("\n");
  }
}

void movePacman() {
  switch (pacman.direction) {
    case 0:
      pacman.y--;
      break;
    case 1:
      pacman.x++;
      break;
    case 2:
      pacman.y++;
      break;
    case 3:
      pacman.x--;
      break;
  }

  if (pacman.x >= BOARD_SIZE - PACMAN_SIZE || pacman.x <= 0) {
    pacman.direction = (pacman.direction + 1) % 4;
  }

  if (pacman.y >= BOARD_SIZE - PACMAN_SIZE || pacman.y <= 0) {
    pacman.direction = (pacman.direction + 1) % 4;
  }
}

int main() {
  pacman.x = 5;
  pacman.y = 5;
  pacman.direction = 0;
  pacman.speed = 1;

  while (1) {
    drawBoard();
    movePacman();
    sleep(pacman.speed);
  }

  return 0;
}