//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: mind-bending
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 20

#define PACMAN_SIZE 10

#define FOOD_SIZE 5

typedef struct Pacman {
  int x, y;
  int dx, dy;
} Pacman;

typedef struct Food {
  int x, y;
} Food;

Pacman pacman;
Food food;

void initialize() {
  pacman.x = MAP_WIDTH / 2;
  pacman.y = MAP_HEIGHT / 2;
  pacman.dx = 1;
  pacman.dy = 0;

  food.x = rand() % MAP_WIDTH;
  food.y = rand() % MAP_HEIGHT;
}

void draw_map() {
  for (int y = 0; y < MAP_HEIGHT; y++) {
    for (int x = 0; x < MAP_WIDTH; x++) {
      if (x == pacman.x && y == pacman.y) {
        printf("O");
      } else if (x == food.x && y == food.y) {
        printf("F");
      } else {
        printf(".");
      }
    }
    printf("\n");
  }
}

void move_pacman() {
  pacman.x += pacman.dx;
  pacman.y += pacman.dy;

  if (pacman.x >= MAP_WIDTH - PACMAN_SIZE || pacman.x < 0) {
    pacman.dx *= -1;
  }

  if (pacman.y >= MAP_HEIGHT - PACMAN_SIZE || pacman.y < 0) {
    pacman.dy *= -1;
  }
}

void eat_food() {
  if (pacman.x == food.x && pacman.y == food.y) {
    initialize();
  }
}

int main() {
  initialize();

  while (1) {
    draw_map();
    move_pacman();
    eat_food();

    sleep(1);
  }

  return 0;
}