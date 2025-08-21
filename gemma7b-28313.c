//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: dynamic
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 10
#define ROAD_LENGTH 100

typedef struct car {
  int x, y, direction, speed;
} car;

car cars[MAX_CARS];

void move_cars() {
  for (int i = 0; i < MAX_CARS; i++) {
    switch (cars[i].direction) {
      case 0:
        cars[i].x++;
        break;
      case 1:
        cars[i].y++;
        break;
      case 2:
        cars[i].x--;
        break;
      case 3:
        cars[i].y--;
        break;
    }

    if (cars[i].x >= ROAD_LENGTH || cars[i].x < 0) {
      cars[i].direction = (cars[i].direction + 1) % 4;
    }

    if (cars[i].y >= ROAD_LENGTH || cars[i].y < 0) {
      cars[i].direction = (cars[i].direction + 1) % 4;
    }
  }
}

void draw_road() {
  for (int i = 0; i < ROAD_LENGTH; i++) {
    for (int j = 0; j < ROAD_LENGTH; j++) {
      if ((i == 0 || i == ROAD_LENGTH - 1) && j > 0 && j < ROAD_LENGTH - 1) {
        printf("=");
      } else if (j == 0 || j == ROAD_LENGTH - 1) {
        printf("|");
      } else {
        printf(" ");
      }
    }

    printf("\n");
  }
}

int main() {
  srand(time(NULL));

  for (int i = 0; i < MAX_CARS; i++) {
    cars[i].x = rand() % ROAD_LENGTH;
    cars[i].y = rand() % ROAD_LENGTH;
    cars[i].direction = rand() % 4;
    cars[i].speed = rand() % 5;
  }

  while (1) {
    move_cars();
    draw_road();
    sleep(1);
  }

  return 0;
}