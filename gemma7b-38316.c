//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: creative
#include <stdio.h>
#include <stdlib.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 10

#define BULLET_SPEED 5
#define SHIP_SPEED 3

#define SHIP_WIDTH 5
#define SHIP_HEIGHT 3

#define NUM_ENEMIES 10

typedef struct Enemy {
  int x;
  int y;
  int direction;
} Enemy;

Enemy enemies[NUM_ENEMIES];

void initializeEnemies() {
  for (int i = 0; i < NUM_ENEMIES; i++) {
    enemies[i].x = rand() % MAP_WIDTH;
    enemies[i].y = rand() % MAP_HEIGHT;
    enemies[i].direction = rand() % 2;
  }
}

void moveEnemies() {
  for (int i = 0; i < NUM_ENEMIES; i++) {
    switch (enemies[i].direction) {
      case 0:
        enemies[i].x++;
        break;
      case 1:
        enemies[i].x--;
        break;
    }
    if (enemies[i].x >= MAP_WIDTH || enemies[i].x <= 0) {
      enemies[i].direction = (enemies[i].direction + 1) % 2;
    }
  }
}

void drawMap() {
  for (int y = 0; y < MAP_HEIGHT; y++) {
    for (int x = 0; x < MAP_WIDTH; x++) {
      int isShipThere = 0;
      for (int i = 0; i < NUM_ENEMIES; i++) {
        if (enemies[i].x == x && enemies[i].y == y) {
          isShipThere = 1;
        }
      }
      if (isShipThere) {
        printf("S");
      } else {
        printf(".");
      }
    }
    printf("\n");
  }
}

int main() {
  initializeEnemies();
  drawMap();
  moveEnemies();
  drawMap();

  return 0;
}