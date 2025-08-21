//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: happy
#include <stdio.h>
#include <stdlib.h>

#define MAP_WIDTH 10
#define MAP_HEIGHT 20

#define PACMAN_WIDTH 10
#define PACMAN_HEIGHT 10

#define FOOD_WIDTH 5
#define FOOD_HEIGHT 5

#define BORDER_WIDTH 2

typedef struct Pacman {
  int x;
  int y;
  int dx;
  int dy;
} Pacman;

typedef struct Food {
  int x;
  int y;
} Food;

Pacman pacman;
Food food;

void draw_map() {
  for (int y = 0; y < MAP_HEIGHT; y++) {
    for (int x = 0; x < MAP_WIDTH; x++) {
      if (x == pacman.x && y == pacman.y) {
        printf("P");
      } else if (x == food.x && y == food.y) {
        printf("F");
      } else if (x == BORDER_WIDTH && y == 0) {
        printf("==");
      } else if (x == BORDER_WIDTH && y == MAP_HEIGHT - 1) {
        printf("==");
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

  if (pacman.x >= MAP_WIDTH - PACMAN_WIDTH || pacman.x <= 0) {
    pacman.dx *= -1;
  }

  if (pacman.y >= MAP_HEIGHT - PACMAN_HEIGHT || pacman.y <= 0) {
    pacman.dy *= -1;
  }
}

void eat_food() {
  if (pacman.x == food.x && pacman.y == food.y) {
    food.x = rand() % MAP_WIDTH;
    food.y = rand() % MAP_HEIGHT;
  }
}

int main() {
  pacman.x = 0;
  pacman.y = 0;
  pacman.dx = 1;
  pacman.dy = 0;

  food.x = rand() % MAP_WIDTH;
  food.y = rand() % MAP_HEIGHT;

  draw_map();

  for (int i = 0; i < 100; i++) {
    move_pacman();
    eat_food();
    draw_map();
  }

  return 0;
}