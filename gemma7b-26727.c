//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: immersive
#include <stdlib.h>
#include <stdio.h>

#define BOARD_SIZE 20
#define PACMAN_SIZE 5

typedef struct Pacman {
  int x, y;
  int direction;
} Pacman;

void draw_board(Pacman pacman) {
  for (int y = 0; y < BOARD_SIZE; y++) {
    for (int x = 0; x < BOARD_SIZE; x++) {
      if (x == pacman.x && y == pacman.y) {
        printf("O ");
      } else if (x == 0 || x == BOARD_SIZE - 1) {
        printf("||");
      } else if (y == 0) {
        printf("||");
      } else {
        printf("  ");
      }
    }
    printf("\n");
  }
}

int main() {
  Pacman pacman;
  pacman.x = 5;
  pacman.y = 5;
  pacman.direction = 0;

  while (1) {
    draw_board(pacman);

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

    if (pacman.x == 0 || pacman.x == BOARD_SIZE - 1) {
      pacman.direction = (pacman.direction + 1) % 4;
    }
    if (pacman.y == 0) {
      pacman.direction = (pacman.direction + 1) % 4;
    }

    if (pacman.x == 10 && pacman.y == 10) {
      printf("You win!");
      break;
    }

    sleep(0.1);
  }

  return 0;
}