//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_SIZE 20
#define PAC_MAN_SIZE 5
#define PELLET_SIZE 2

int map[MAP_SIZE][MAP_SIZE];
int pac_man_x, pac_man_y;
int pellets_left;
int score;

void draw_map() {
  for (int y = 0; y < MAP_SIZE; y++) {
    for (int x = 0; x < MAP_SIZE; x++) {
      if (map[y][x] == 1) {
        printf("#");
      } else if (map[y][x] == 2) {
        printf("o");
      } else {
        printf(" ");
      }
    }
    printf("\n");
  }
}

void move_pac_man(int direction) {
  switch (direction) {
    case 0:
      pac_man_y--;
      break;
    case 1:
      pac_man_y++;
      break;
    case 2:
      pac_man_x--;
      break;
    case 3:
      pac_man_x++;
      break;
  }

  if (map[pac_man_y][pac_man_x] == 1) {
    map[pac_man_y][pac_man_x] = 3;
    pellets_left--;
  }
}

void spawn_pellets() {
  int x = rand() % MAP_SIZE;
  int y = rand() % MAP_SIZE;

  if (map[y][x] != 1) {
    map[y][x] = 2;
  } else {
    spawn_pellets();
  }
}

void game_over() {
  printf("Game Over! Your score: %d", score);
  exit(0);
}

int main() {
  // Initialize the map
  for (int y = 0; y < MAP_SIZE; y++) {
    for (int x = 0; x < MAP_SIZE; x++) {
      map[y][x] = 0;
    }
  }

  // Spawn the pellets
  pellets_left = 10;
  spawn_pellets();

  // Initialize Pac-Man's position
  pac_man_x = 5;
  pac_man_y = 5;

  // Start the game loop
  while (pellets_left) {
    draw_map();

    // Get the direction of Pac-Man
    int direction = getchar();

    // Move Pac-Man
    move_pac_man(direction);

    // Check if Pac-Man has eaten a pellet
    if (map[pac_man_y][pac_man_x] == 2) {
      score++;
      spawn_pellets();
    }

    // Check if Pac-Man has collided with the border or a pellet
    if (map[pac_man_y][pac_man_x] == 1 || map[pac_man_y][pac_man_x] == 3) {
      game_over();
    }
  }

  return 0;
}