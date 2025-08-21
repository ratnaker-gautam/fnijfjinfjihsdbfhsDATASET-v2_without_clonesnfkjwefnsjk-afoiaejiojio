//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_Enemies 10
#define SCREEN_WIDTH 50
#define SCREEN_HEIGHT 20

typedef struct enemy {
  int x;
  int y;
  int direction;
  int speed;
} enemy;

enemy enemies[MAX_Enemies];

void initialize_enemies() {
  for (int i = 0; i < MAX_Enemies; i++) {
    enemies[i].x = rand() % SCREEN_WIDTH;
    enemies[i].y = rand() % SCREEN_HEIGHT;
    enemies[i].direction = rand() % 2;
    enemies[i].speed = 1 + rand() % 3;
  }
}

void move_enemies() {
  for (int i = 0; i < MAX_Enemies; i++) {
    switch (enemies[i].direction) {
      case 0:
        enemies[i].x++;
        break;
      case 1:
        enemies[i].x--;
        break;
    }

    enemies[i].y++;

    if (enemies[i].y >= SCREEN_HEIGHT) {
      enemies[i].direction = (enemies[i].direction + 1) % 2;
      enemies[i].y = 0;
    }
  }
}

void draw_enemies() {
  for (int i = 0; i < MAX_Enemies; i++) {
    printf("o ");
  }
  printf("\n");
}

int main() {
  initialize_enemies();

  while (1) {
    move_enemies();
    draw_enemies();

    if (rand() % 100 == 0) {
      // Spawn new enemy
      initialize_enemies();
    }

    if (enemies[0].x >= SCREEN_WIDTH || enemies[0].x <= 0) {
      // Game over
      printf("Game over!\n");
      break;
    }
  }

  return 0;
}