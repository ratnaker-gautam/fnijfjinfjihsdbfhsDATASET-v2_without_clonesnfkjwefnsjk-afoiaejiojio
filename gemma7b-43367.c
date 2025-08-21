//Gemma-7B DATASET v1.0 Category: Pac-Man Game Clone ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_SIZE 20
#define PACMAN_SIZE 5

typedef struct Pacman {
  int x, y;
  int direction;
} Pacman;

Pacman pacman;
int map[MAP_SIZE][MAP_SIZE];

void initializeMap() {
  for (int i = 0; i < MAP_SIZE; i++) {
    for (int j = 0; j < MAP_SIZE; j++) {
      map[i][j] = 0;
    }
  }
  map[ pacman.x ][pacman.y] = PACMAN_SIZE;
}

void drawMap() {
  for (int i = 0; i < MAP_SIZE; i++) {
    for (int j = 0; j < MAP_SIZE; j++) {
      if (map[i][j] == PACMAN_SIZE) {
        printf("P");
      } else if (map[i][j] == 1) {
        printf("#");
      } else {
        printf(" ");
      }
    }
    printf("\n");
  }
}

void movePacman() {
  switch (pacman.direction) {
    case 0:
      pacman.y--;
      break;
    case 1:
      pacman.x++;
      break;
    case 2:
      pacman.y++;
      break;
    case 3:
      pacman.x--;
      break;
  }

  if (map[pacman.x][pacman.y] == 1) {
    pacman.direction = 0;
  }
}

int main() {
  initializeMap();
  drawMap();

  while (1) {
    movePacman();
    drawMap();

    if (pacman.x == MAP_SIZE - 1 && pacman.y == MAP_SIZE - 1) {
      printf("You win!");
      break;
    }
    sleep(0.1);
  }

  return 0;
}