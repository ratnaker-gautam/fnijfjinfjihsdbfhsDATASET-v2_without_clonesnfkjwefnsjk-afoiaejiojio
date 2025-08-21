//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 20
#define PACMAN_SIZE 5

typedef struct Pacman {
  int x;
  int y;
  int direction;
} Pacman;

Pacman pacman;

void initialize_pacman() {
  pacman.x = BOARD_SIZE / 2;
  pacman.y = BOARD_SIZE - 1;
  pacman.direction = 0;
}

void move_pacman() {
  switch (pacman.direction) {
    case 0:
      pacman.x--;
      break;
    case 1:
      pacman.y--;
      break;
    case 2:
      pacman.x++;
      break;
    case 3:
      pacman.y++;
      break;
  }
}

void draw_pacman() {
  for (int x = pacman.x - PACMAN_SIZE / 2; x < pacman.x + PACMAN_SIZE / 2; x++) {
    for (int y = pacman.y - PACMAN_SIZE / 2; y < pacman.y + PACMAN_SIZE / 2; y++) {
      printf("%c", '#');
    }
  }
  printf("\n");
}

int main() {
  initialize_pacman();

  for (int i = 0; i < 100; i++) {
    move_pacman();
    draw_pacman();
  }

  return 0;
}