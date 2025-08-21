//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: irregular
#include <stdio.h>
#include <stdlib.h>

#define LEFT 0
#define RIGHT 1
#define UP 2
#define DOWN 3

#define MAP_SIZE 10
#define PACMAN_SIZE 5

typedef struct Pacman {
  int x;
  int y;
  int direction;
  int speed;
} Pacman;

Pacman pac;

void drawMap() {
  for (int y = 0; y < MAP_SIZE; y++) {
    for (int x = 0; x < MAP_SIZE; x++) {
      if (x == pac.x && y == pac.y) {
        printf("O ");
      } else if (x == pac.x && y == pac.y - 1) {
        printf("X ");
      } else {
        printf(". ");
      }
    }
    printf("\n");
  }
}

void movePacman() {
  switch (pac.direction) {
    case LEFT:
      pac.x--;
      break;
    case RIGHT:
      pac.x++;
      break;
    case UP:
      pac.y--;
      break;
    case DOWN:
      pac.y++;
      break;
  }
}

int main() {
  pac.x = 0;
  pac.y = 0;
  pac.direction = RIGHT;
  pac.speed = 1;

  while (1) {
    drawMap();
    movePacman();

    if (pac.x >= MAP_SIZE - PACMAN_SIZE || pac.x <= 0) {
      pac.direction = UP;
    }
    if (pac.y >= MAP_SIZE - PACMAN_SIZE || pac.y <= 0) {
      pac.direction = RIGHT;
    }

    sleep(pac.speed);
  }

  return 0;
}