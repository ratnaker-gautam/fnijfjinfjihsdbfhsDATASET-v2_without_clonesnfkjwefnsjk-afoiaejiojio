//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 20

typedef struct Pacman {
  int x, y;
  int dx, dy;
} Pacman;

Pacman pacman;

void draw_board() {
  for (int y = 0; y < BOARD_SIZE; y++) {
    for (int x = 0; x < BOARD_SIZE; x++) {
      if (x == pacman.x && y == pacman.y) {
        printf("O ");
      } else if (x == 0 || y == 0) {
        printf("X ");
      } else {
        printf(". ");
      }
    }
    printf("\n");
  }
}

void move_pacman() {
  pacman.x += pacman.dx;
  pacman.y += pacman.dy;

  if (pacman.x >= BOARD_SIZE - 1) {
    pacman.dx = -1;
  } else if (pacman.x <= 0) {
    pacman.dx = 1;
  }

  if (pacman.y >= BOARD_SIZE - 1) {
    pacman.dy = -1;
  } else if (pacman.y <= 0) {
    pacman.dy = 1;
  }
}

int main() {
  pacman.x = 5;
  pacman.y = 5;
  pacman.dx = 1;
  pacman.dy = 1;

  while (1) {
    draw_board();
    move_pacman();
    sleep(1);
  }

  return 0;
}