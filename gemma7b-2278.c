//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 20

#define PACMAN_WIDTH 2
#define PACMAN_HEIGHT 2

#define FOOD_WIDTH 2
#define FOOD_HEIGHT 2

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
      } else if (x == BORDER_WIDTH || x == MAP_WIDTH - BORDER_WIDTH) {
        printf("|");
      } else if (y == BORDER_WIDTH || y == MAP_HEIGHT - BORDER_WIDTH) {
        printf("|");
      } else {
        printf(" ");
      }
    }
    printf("\n");
  }
}

void move_pacman() {
  pacman.x += pacman.dx;
  pacman.y += pacman.dy;

  if (pacman.x < 0) {
    pacman.dx = 1;
  } else if (pacman.x >= MAP_WIDTH - PACMAN_WIDTH) {
    pacman.dx = -1;
  }

  if (pacman.y < 0) {
    pacman.dy = 1;
  } else if (pacman.y >= MAP_HEIGHT - PACMAN_HEIGHT) {
    pacman.dy = -1;
  }
}

void eat_food() {
  if (pacman.x == food.x && pacman.y == food.y) {
    food.x = rand() % MAP_WIDTH;
    food.y = rand() % MAP_HEIGHT;
  }
}

int main() {
  srand(time(NULL));

  pacman.x = 5;
  pacman.y = 5;
  pacman.dx = 1;
  pacman.dy = 1;

  food.x = rand() % MAP_WIDTH;
  food.y = rand() % MAP_HEIGHT;

  draw_map();

  while (1) {
    move_pacman();
    draw_map();
    eat_food();

    if (pacman.x == food.x && pacman.y == food.y) {
      printf("You Win!");
      break;
    }
  }

  return 0;
}