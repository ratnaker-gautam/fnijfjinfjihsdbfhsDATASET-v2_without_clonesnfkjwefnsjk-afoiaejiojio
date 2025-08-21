//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SCREEN_WIDTH 20
#define SCREEN_HEIGHT 20

#define PACMAN_SIZE 5
#define FOOD_SIZE 2

typedef struct Pacman {
  int x;
  int y;
  int direction;
} Pacman;

typedef struct Food {
  int x;
  int y;
} Food;

Pacman pacman;
Food food;

void initialize() {
  pacman.x = SCREEN_WIDTH / 2;
  pacman.y = SCREEN_HEIGHT - 1;
  pacman.direction = 1;

  food.x = rand() % SCREEN_WIDTH;
  food.y = rand() % SCREEN_HEIGHT;
}

void draw() {
  system("clear");

  for (int y = 0; y < SCREEN_HEIGHT; y++) {
    for (int x = 0; x < SCREEN_WIDTH; x++) {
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

void update() {
  switch (pacman.direction) {
    case 1:
      pacman.x++;
      break;
    case 2:
      pacman.x--;
      break;
    case 3:
      pacman.y++;
      break;
    case 4:
      pacman.y--;
      break;
  }

  if (pacman.x >= SCREEN_WIDTH - PACMAN_SIZE || pacman.x <= 0) {
    pacman.direction *= -1;
  }

  if (pacman.y >= SCREEN_HEIGHT - FOOD_SIZE || pacman.y <= 0) {
    pacman.direction *= -1;
  }

  if (pacman.x == food.x && pacman.y == food.y) {
    initialize();
  }
}

int main() {
  initialize();

  while (1) {
    draw();
    update();
    sleep(0.1);
  }

  return 0;
}