//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 51
#define HEIGHT 25

typedef struct Pacman {
  int x;
  int y;
  int direction;
  int speed;
} Pacman;

Pacman pacman;

void draw_map(void) {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      if (x == pacman.x && y == pacman.y) {
        printf("P");
      } else if (x == 0 || x == WIDTH - 1) {
        printf("==");
      } else if (y == 0) {
        printf("||");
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
      pacman.x--;
      break;
    case 2:
      pacman.y++;
      break;
    case 3:
      pacman.y--;
      break;
  }

  if (pacman.x < 0 || pacman.x >= WIDTH) {
    pacman.direction = (pacman.direction + 1) % 4;
  }

  if (pacman.y < 0 || pacman.y >= HEIGHT) {
    pacman.direction = (pacman.direction + 1) % 4;
  }
}

int main() {
  srand(time(NULL));

  pacman.x = WIDTH / 2;
  pacman.y = HEIGHT - 1;
  pacman.direction = 0;
  pacman.speed = 2;

  while (1) {
    draw_map();
    move_pacman();
    sleep(pacman.speed);
  }

  return 0;
}