//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: Cryptic
#include <stdlib.h>
#include <time.h>

#define LEFT 0
#define RIGHT 1
#define UP 2
#define DOWN 3

#define MAP_WIDTH 20
#define MAP_HEIGHT 20

#define PAC_MAN_SIZE 5

typedef struct Pacman {
  int x, y;
  int direction;
  int speed;
} Pacman;

Pacman pacman;

void draw_map() {
  for (int y = 0; y < MAP_HEIGHT; y++) {
    for (int x = 0; x < MAP_WIDTH; x++) {
      if (x == pacman.x && y == pacman.y) {
        printf("O");
      } else if (x == 0 || x == MAP_WIDTH - 1) {
        printf("|");
      } else if (y == 0 || y == MAP_HEIGHT - 1) {
        printf("_");
      } else {
        printf(" ");
      }
    }
    printf("\n");
  }
}

void move_pacman() {
  switch (pacman.direction) {
    case LEFT:
      pacman.x--;
      break;
    case RIGHT:
      pacman.x++;
      break;
    case UP:
      pacman.y--;
      break;
    case DOWN:
      pacman.y++;
      break;
  }
}

void update_pacman() {
  move_pacman();
  draw_map();
}

int main() {
  srand(time(NULL));

  pacman.x = MAP_WIDTH / 2;
  pacman.y = MAP_HEIGHT / 2;
  pacman.direction = RIGHT;
  pacman.speed = 1;

  while (1) {
    update_pacman();

    if (pacman.x == 0 || pacman.x == MAP_WIDTH - 1) {
      pacman.direction = (pacman.direction + 1) % 4;
    }
    if (pacman.y == 0 || pacman.y == MAP_HEIGHT - 1) {
      pacman.direction = (pacman.direction + 1) % 4;
    }

    if (pacman.speed > 0) {
      sleep(0.05);
    } else {
      break;
    }
  }

  return 0;
}