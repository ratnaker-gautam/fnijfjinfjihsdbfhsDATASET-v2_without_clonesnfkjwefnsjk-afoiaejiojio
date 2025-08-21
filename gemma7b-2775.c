//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 20
#define PACMAN_SIZE 5

typedef struct Pacman {
  int x, y;
  int direction;
} Pacman;

Pacman pacman;

void draw_board(void) {
  for (int y = 0; y < BOARD_SIZE; y++) {
    for (int x = 0; x < BOARD_SIZE; x++) {
      if (x == pacman.x && y == pacman.y) {
        printf("O");
      } else {
        printf(".");
      }
    }
    printf("\n");
  }
}

void move_pacman(void) {
  switch (pacman.direction) {
    case 0:
      pacman.x++;
      break;
    case 1:
      pacman.y--;
      break;
    case 2:
      pacman.x--;
      break;
    case 3:
      pacman.y++;
      break;
  }

  if (pacman.x >= BOARD_SIZE - PACMAN_SIZE || pacman.x < 0) {
    pacman.direction = (pacman.direction + 1) % 4;
  }

  if (pacman.y >= BOARD_SIZE - PACMAN_SIZE || pacman.y < 0) {
    pacman.direction = (pacman.direction + 1) % 4;
  }
}

int main() {
  pacman.x = 10;
  pacman.y = 10;
  pacman.direction = 0;

  while (1) {
    draw_board();
    move_pacman();
  }

  return 0;
}