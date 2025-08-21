//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define LEFT_WALL 0
#define RIGHT_WALL 1
#define TOP_WALL 2
#define BOTTOM_WALL 3

#define PAC_MAN_WIDTH 5
#define PAC_MAN_HEIGHT 3

typedef struct Pacman {
  int x, y;
  int direction;
} Pacman;

Pacman pacman;

void draw_pacman(Pacman pac) {
  switch (pac.direction) {
    case LEFT_WALL:
      printf("           /\n"
             "          |||\n"
             "           \__)\n");
      break;
    case RIGHT_WALL:
      printf("           \__)\n"
             "          |||\n"
             "           /\n");
      break;
    case TOP_WALL:
      printf("           /\n"
             "          |||\n"
             "           \__)\n");
      break;
    case BOTTOM_WALL:
      printf("           \__)\n"
             "          |||\n"
             "           /\n");
      break;
  }
}

void move_pacman(Pacman pac) {
  switch (pac.direction) {
    case LEFT_WALL:
      pac.x--;
      break;
    case RIGHT_WALL:
      pac.x++;
      break;
    case TOP_WALL:
      pac.y--;
      break;
    case BOTTOM_WALL:
      pac.y++;
      break;
  }
}

int main() {
  pacman.x = 5;
  pacman.y = 5;
  pacman.direction = RIGHT_WALL;

  while (1) {
    draw_pacman(pacman);
    move_pacman(pacman);

    if (pacman.x == 0 || pacman.x == PAC_MAN_WIDTH - 1) {
      pacman.direction = (pacman.direction == LEFT_WALL) ? RIGHT_WALL : LEFT_WALL;
    }

    if (pacman.y == 0 || pacman.y == PAC_MAN_HEIGHT - 1) {
      pacman.direction = (pacman.direction == TOP_WALL) ? BOTTOM_WALL : TOP_WALL;
    }

    sleep(1);
  }

  return 0;
}