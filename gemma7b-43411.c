//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SCREEN_WIDTH 50
#define SCREEN_HEIGHT 20

#define PLAYER_WIDTH 5
#define PLAYER_HEIGHT 1

#define BULLET_WIDTH 1
#define BULLET_HEIGHT 1

#define NUM_BULLETS 5

struct Bullet {
  int x;
  int y;
  int dx;
  int dy;
};

struct Ship {
  int x;
  int y;
  int dx;
  int dy;
  int health;
};

void initializeGame(struct Ship *ship, struct Bullet *bullets) {
  ship->x = SCREEN_WIDTH / 2 - PLAYER_WIDTH / 2;
  ship->y = SCREEN_HEIGHT - PLAYER_HEIGHT - 1;
  ship->dx = 0;
  ship->dy = 0;
  ship->health = 3;

  for (int i = 0; i < NUM_BULLETS; i++) {
    bullets[i].x = -1;
    bullets[i].y = -1;
    bullets[i].dx = 0;
    bullets[i].dy = 0;
  }
}

void drawGame(struct Ship *ship, struct Bullet *bullets) {
  for (int y = 0; y < SCREEN_HEIGHT; y++) {
    for (int x = 0; x < SCREEN_WIDTH; x++) {
      if (x == ship->x && y == ship->y) {
        printf("S");
      } else if (bullets[0].x == x && bullets[0].y == y) {
        printf("B");
      } else if (bullets[1].x == x && bullets[1].y == y) {
        printf("B");
      } else if (bullets[2].x == x && bullets[2].y == y) {
        printf("B");
      } else if (bullets[3].x == x && bullets[3].y == y) {
        printf("B");
      } else if (bullets[4].x == x && bullets[4].y == y) {
        printf("B");
      } else {
        printf(".");
      }
    }

    printf("\n");
  }
}

int main() {
  struct Ship ship;
  struct Bullet bullets[NUM_BULLETS];

  initializeGame(&ship, bullets);

  drawGame(&ship, bullets);

  return 0;
}