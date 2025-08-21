//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: visionary
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 10
#define HEIGHT 20

#define PAC_MAN_SIZE 5

typedef struct Pacman {
  int x;
  int y;
  int direction;
} Pacman;

Pacman pacman;

void draw_map() {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      if (x == pacman.x && y == pacman.y) {
        printf("O ");
      } else if (x == 0) {
        printf("==");
      } else if (x == WIDTH - 1) {
        printf("==");
      } else {
        printf(". ");
      }
    }
    printf("\n");
  }
}

void move_pacman() {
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

  if (pacman.x < 0) {
    pacman.direction = 0;
  } else if (pacman.x >= WIDTH - PAC_MAN_SIZE) {
    pacman.direction = 2;
  }

  if (pacman.y < 0) {
    pacman.direction = 1;
  } else if (pacman.y >= HEIGHT - PAC_MAN_SIZE) {
    pacman.direction = 3;
  }
}

int main() {
  pacman.x = WIDTH / 2;
  pacman.y = HEIGHT - 1;
  pacman.direction = 0;

  draw_map();

  for (int i = 0; i < 1000; i++) {
    move_pacman();
    draw_map();
  }

  return 0;
}