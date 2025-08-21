//Gemma-7B DATASET v1.0 Category: Weather simulation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_RAIN_DROPS 100

typedef struct RainDrop {
  int x, y, size, speed;
  char direction;
} RainDrop;

RainDrop drops[NUM_RAIN_DROPS];

void initializeDrops() {
  for (int i = 0; i < NUM_RAIN_DROPS; i++) {
    drops[i].x = rand() % 1000;
    drops[i].y = rand() % 600;
    drops[i].size = rand() % 5 + 1;
    drops[i].speed = rand() % 2 + 1;
    drops[i].direction = (rand() % 2) ? 'H' : 'V';
  }
}

void updateDrops() {
  for (int i = 0; i < NUM_RAIN_DROPS; i++) {
    switch (drops[i].direction) {
      case 'H':
        drops[i].x += drops[i].speed;
        break;
      case 'V':
        drops[i].y += drops[i].speed;
        break;
    }

    if (drops[i].x > 1000 || drops[i].x < 0) {
      drops[i].direction = (rand() % 2) ? 'V' : 'H';
    }

    if (drops[i].y > 600) {
      drops[i].direction = 'H';
    }
  }
}

void drawDrops() {
  for (int i = 0; i < NUM_RAIN_DROPS; i++) {
    printf("(");
    printf("%d, %d)", drops[i].x, drops[i].y);
    printf(") size: %d, speed: %d, direction: %c\n", drops[i].size, drops[i].speed, drops[i].direction);
  }
}

int main() {
  initializeDrops();
  updateDrops();
  drawDrops();

  return 0;
}