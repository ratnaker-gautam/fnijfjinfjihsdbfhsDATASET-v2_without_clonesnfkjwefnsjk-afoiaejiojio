//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_SIZE 20
#define PACMAN_SIZE 5

typedef struct Pacman {
  int x;
  int y;
  int direction;
  int speed;
} Pacman;

Pacman pacman;

void draw_map(int **map, Pacman pac) {
  for (int y = 0; y < MAP_SIZE; y++) {
    for (int x = 0; x < MAP_SIZE; x++) {
      if (map[y][x] == 1) {
        printf("#");
      } else if (pac.x == x && pac.y == y) {
        printf("O");
      } else {
        printf(" ");
      }
    }
    printf("\n");
  }
}

void move_pacman(Pacman pac) {
  switch (pac.direction) {
    case 0:
      pac.x--;
      break;
    case 1:
      pac.x++;
      break;
    case 2:
      pac.y--;
      break;
    case 3:
      pac.y++;
      break;
  }

  if (pac.x < 0 || pac.x >= MAP_SIZE - 1) {
    pac.direction = (pac.direction + 1) % 4;
  }

  if (pac.y < 0 || pac.y >= MAP_SIZE - 1) {
    pac.direction = (pac.direction + 1) % 4;
  }
}

int main() {
  int map[MAP_SIZE][MAP_SIZE] = {{1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
  {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
  {1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 1},
  {1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 1},
  {1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 1},
  {1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 1},
  {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
  {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
  };

  pacman.x = 0;
  pacman.y = 0;
  pacman.direction = 0;
  pacman.speed = 1;

  draw_map(map, pacman);

  while (1) {
    move_pacman(pacman);
    draw_map(map, pacman);

    if (map[pacman.y][pacman.x] == 0) {
      printf("You win!");
      break;
    }

    sleep(pacman.speed);
  }

  return 0;
}