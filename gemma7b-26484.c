//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: Alan Turing
#include <stdlib.h>
#include <stdio.h>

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
  char direction;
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
        printf("O");
      } else if (x == food.x && y == food.y) {
        printf("F");
      } else if (x == BORDER_WIDTH && y == BORDER_WIDTH) {
        printf("+");
      } else {
        printf(".");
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

void eat_food() {
  if (pacman.x == food.x && pacman.y == food.y) {
    food.x = rand() % MAP_WIDTH;
    food.y = rand() % MAP_HEIGHT;
  }
}

int main() {
  pacman.x = 5;
  pacman.y = 5;
  pacman.direction = 'w';

  food.x = rand() % MAP_WIDTH;
  food.y = rand() % MAP_HEIGHT;

  while (1) {
    draw_map();
    move_pacman();
    eat_food();
  }

  return 0;
}