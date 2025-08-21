//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SCREEN_WIDTH 20
#define SCREEN_HEIGHT 20

#define PACMAN_WIDTH 5
#define PACMAN_HEIGHT 5

#define FOOD_WIDTH 10
#define FOOD_HEIGHT 10

#define WALL_WIDTH 2
#define WALL_HEIGHT 2

typedef struct Pacman {
  int x;
  int y;
  int direction;
} Pacman;

typedef struct Food {
  int x;
  int y;
} Food;

typedef struct Wall {
  int x;
  int y;
} Wall;

Pacman pacman;
Food food;
Wall walls[4];

void initialize() {
  pacman.x = SCREEN_WIDTH / 2;
  pacman.y = SCREEN_HEIGHT - 1;
  pacman.direction = 0;

  food.x = rand() % SCREEN_WIDTH;
  food.y = rand() % SCREEN_HEIGHT;

  walls[0].x = 0;
  walls[0].y = 0;
  walls[1].x = SCREEN_WIDTH - 1;
  walls[1].y = 0;
  walls[2].x = SCREEN_WIDTH - 1;
  walls[2].y = SCREEN_HEIGHT - 1;
  walls[3].x = 0;
  walls[3].y = SCREEN_HEIGHT - 1;
}

void draw() {
  for (int y = 0; y < SCREEN_HEIGHT; y++) {
    for (int x = 0; x < SCREEN_WIDTH; x++) {
      if (x == pacman.x && y == pacman.y) {
        printf("o ");
      } else if (x == food.x && y == food.y) {
        printf("F ");
      } else if (walls[0].x == x && walls[0].y == y ||
             walls[1].x == x && walls[1].y == y ||
             walls[2].x == x && walls[2].y == y ||
             walls[3].x == x && walls[3].y == y) {
        printf("# ");
      } else {
        printf(". ");
      }
    }

    printf("\n");
  }
}

void movePacman() {
  switch (pacman.direction) {
    case 0:
      pacman.x--;
      break;
    case 1:
      pacman.x++;
      break;
    case 2:
      pacman.y--;
      break;
    case 3:
      pacman.y++;
      break;
  }

  if (pacman.x < 0 || pacman.x >= SCREEN_WIDTH) {
    pacman.direction = (pacman.direction + 1) % 4;
  }

  if (pacman.y < 0 || pacman.y >= SCREEN_HEIGHT) {
    pacman.direction = (pacman.direction + 1) % 4;
  }
}

void main() {
  initialize();

  while (1) {
    draw();
    movePacman();

    if (pacman.x == food.x && pacman.y == food.y) {
      initialize();
    }

    sleep(0.1);
  }
}