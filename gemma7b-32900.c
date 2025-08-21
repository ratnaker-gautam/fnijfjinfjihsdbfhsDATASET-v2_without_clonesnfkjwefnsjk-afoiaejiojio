//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_SIZE 20
#define PAC_MAN_SIZE 5

typedef struct Pacman {
  int x, y;
  char direction;
} Pacman;

Pacman pacman;

void draw_map() {
  for (int y = 0; y < MAP_SIZE; y++) {
    for (int x = 0; x < MAP_SIZE; x++) {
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
  switch (pacman.direction) {
    case 'w':
      pacman.y--;
      break;
    case 'a':
      pacman.x--;
      break;
    case 's':
      pacman.y++;
      break;
    case 'd':
      pacman.x++;
      break;
  }
}

int main() {
  pacman.x = MAP_SIZE / 2;
  pacman.y = MAP_SIZE / 2;
  pacman.direction = 'w';

  srand(time(NULL));

  while (1) {
    draw_map();
    move_pacman();

    if (pacman.x == 0 || pacman.x == MAP_SIZE - 1) {
      pacman.direction = 's';
    }
    if (pacman.y == 0 || pacman.y == MAP_SIZE - 1) {
      pacman.direction = 'w';
    }

    if (rand() % 100 == 0) {
      pacman.direction = (char)rand() % 4 + 'w';
    }

    sleep(0.1);
  }

  return 0;
}