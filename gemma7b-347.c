//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: medieval
#include <stdio.h>
#include <stdlib.h>

#define MAX_ENEMIES 5

typedef struct Enemy {
  int x, y;
  char direction;
} Enemy;

Enemy enemies[MAX_ENEMIES];

void initializeEnemies() {
  for (int i = 0; i < MAX_ENEMIES; i++) {
    enemies[i].x = rand() % 80;
    enemies[i].y = rand() % 20;
    enemies[i].direction = 'a' + rand() % 4;
  }
}

void moveEnemies() {
  for (int i = 0; i < MAX_ENEMIES; i++) {
    switch (enemies[i].direction) {
      case 'a':
        enemies[i].x--;
        break;
      case 'd':
        enemies[i].x++;
        break;
      case 'w':
        enemies[i].y--;
        break;
      case 's':
        enemies[i].y++;
        break;
    }

    if (enemies[i].x < 0) {
      enemies[i].direction = 'd';
    } else if (enemies[i].x >= 80) {
      enemies[i].direction = 'a';
    }

    if (enemies[i].y < 0) {
      enemies[i].direction = 's';
    } else if (enemies[i].y >= 20) {
      enemies[i].direction = 'w';
    }
  }
}

int main() {
  initializeEnemies();
  moveEnemies();

  return 0;
}