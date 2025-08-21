//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_SIZE 20
#define PACMAN_SIZE 5
#define FOOD_SIZE 3

typedef struct Pacman {
  int x, y;
  int direction;
} Pacman;

typedef struct Food {
  int x, y;
} Food;

Pacman pacman;
Food food;

void initialize() {
  pacman.x = 0;
  pacman.y = 0;
  pacman.direction = 1;

  food.x = rand() % MAP_SIZE;
  food.y = rand() % MAP_SIZE;
}

void draw_map() {
  for (int i = 0; i < MAP_SIZE; i++) {
    for (int j = 0; j < MAP_SIZE; j++) {
      if (i == pacman.x && j == pacman.y) {
        printf("O ");
      } else if (i == food.x && j == food.y) {
        printf("F ");
      } else {
        printf(". ");
      }
    }
    printf("\n");
  }
}

void move_pacman() {
  switch (pacman.direction) {
    case 1:
      pacman.x++;
      break;
    case 2:
      pacman.y--;
      break;
    case 3:
      pacman.x--;
      break;
    case 4:
      pacman.y++;
      break;
  }

  if (pacman.x >= MAP_SIZE - PACMAN_SIZE || pacman.x <= 0) {
    pacman.direction *= -1;
  }

  if (pacman.y >= MAP_SIZE - PACMAN_SIZE || pacman.y <= 0) {
    pacman.direction *= -1;
  }
}

int main() {
  initialize();

  while (1) {
    draw_map();
    move_pacman();

    if (pacman.x == food.x && pacman.y == food.y) {
      initialize();
    }

    sleep(0.1);
  }

  return 0;
}