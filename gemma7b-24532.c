//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_SIZE 20
#define PACMAN_SIZE 5

#define LEFT 0
#define RIGHT 1
#define UP 2
#define DOWN 3

#define FOOD_COUNT 50

int map[MAP_SIZE][MAP_SIZE] = {{0}};
int pacman_x = 0, pacman_y = 0;
int food_count = FOOD_COUNT;

void draw_map() {
  for (int y = 0; y < MAP_SIZE; y++) {
    for (int x = 0; x < MAP_SIZE; x++) {
      printf("%c ", map[x][y] ? '#' : '.');
    }
    printf("\n");
  }
}

void move_pacman(int direction) {
  switch (direction) {
    case LEFT:
      pacman_x--;
      break;
    case RIGHT:
      pacman_x++;
      break;
    case UP:
      pacman_y--;
      break;
    case DOWN:
      pacman_y++;
      break;
  }
}

void eat_food() {
  if (map[pacman_x][pacman_y] == 1) {
    map[pacman_x][pacman_y] = 0;
    food_count--;
  }
}

int main() {
  srand(time(NULL));

  // Initialize the map
  for (int y = 0; y < MAP_SIZE; y++) {
    for (int x = 0; x < MAP_SIZE; x++) {
      map[x][y] = rand() % 2 == 0 ? 1 : 0;
    }
  }

  // Place the pacman
  pacman_x = MAP_SIZE / 2;
  pacman_y = MAP_SIZE / 2;

  // Place the food
  for (int i = 0; i < food_count; i++) {
    map[rand() % MAP_SIZE][rand() % MAP_SIZE] = 1;
  }

  // Game loop
  while (food_count > 0) {
    draw_map();

    int direction = rand() % 4;

    move_pacman(direction);

    eat_food();
  }

  draw_map();

  printf("Game Over!");

  return 0;
}