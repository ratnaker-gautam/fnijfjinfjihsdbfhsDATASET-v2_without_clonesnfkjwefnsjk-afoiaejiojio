//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: real-life
#include <stdio.h>
#include <stdlib.h>

#define MAP_SIZE 20

typedef struct Pacman {
  int x, y;
  int direction;
  int speed;
} Pacman;

Pacman pacman;

void draw_map() {
  for (int y = 0; y < MAP_SIZE; y++) {
    for (int x = 0; x < MAP_SIZE; x++) {
      if (x == pacman.x && y == pacman.y) {
        printf("O");
      } else if (x == 0 || x == MAP_SIZE - 1) {
        printf("==");
      } else if (y == 0 || y == MAP_SIZE - 1) {
        printf("||");
      } else {
        printf(" ");
      }
    }
    printf("\n");
  }
}

void move_pacman() {
  switch (pacman.direction) {
    case 0:
      pacman.x++;
      break;
    case 1:
      pacman.y++;
      break;
    case 2:
      pacman.x--;
      break;
    case 3:
      pacman.y--;
      break;
  }

  if (pacman.x < 0 || pacman.x >= MAP_SIZE - 1) {
    pacman.direction = (pacman.direction + 1) % 4;
  }

  if (pacman.y < 0 || pacman.y >= MAP_SIZE - 1) {
    pacman.direction = (pacman.direction + 1) % 4;
  }
}

int main() {
  pacman.x = 5;
  pacman.y = 5;
  pacman.direction = 0;
  pacman.speed = 1;

  draw_map();

  for (int i = 0; i < 1000; i++) {
    move_pacman();
    draw_map();
  }

  return 0;
}