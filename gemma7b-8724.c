//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: funny
#include <stdio.h>
#include <stdlib.h>

#define MAP_SIZE 20

typedef struct Pacman {
  int x;
  int y;
  int direction;
} Pacman;

Pacman pacman;

void draw_map() {
  for (int y = 0; y < MAP_SIZE; y++) {
    for (int x = 0; x < MAP_SIZE; x++) {
      if (x == pacman.x && y == pacman.y) {
        printf("P ");
      } else if (x == 0 && y == 0) {
        printf("O ");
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
      pacman.y--;
      break;
    case 1:
      pacman.x++;
      break;
    case 2:
      pacman.y++;
      break;
    case 3:
      pacman.x--;
      break;
  }
}

void eat_fruit() {
  if (pacman.x == 0 && pacman.y == 0) {
    printf("You ate the fruit!\n");
    pacman.direction = rand() % 4;
  }
}

int main() {
  pacman.x = MAP_SIZE / 2;
  pacman.y = MAP_SIZE / 2;
  pacman.direction = rand() % 4;

  while (1) {
    draw_map();
    move_pacman();
    eat_fruit();

    if (pacman.x == MAP_SIZE - 1 && pacman.y == MAP_SIZE - 1) {
      printf("You won!\n");
      break;
    }
  }

  return 0;
}