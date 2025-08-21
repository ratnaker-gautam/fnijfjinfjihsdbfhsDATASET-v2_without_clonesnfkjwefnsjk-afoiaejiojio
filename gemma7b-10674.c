//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: happy
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 10
#define ROAD_LENGTH 20

typedef struct Car {
  int x, y;
  int direction;
  int speed;
} Car;

Car cars[MAX_CARS];

void initializeCars() {
  for (int i = 0; i < MAX_CARS; i++) {
    cars[i].x = rand() % ROAD_LENGTH;
    cars[i].y = rand() % ROAD_LENGTH;
    cars[i].direction = rand() % 4;
    cars[i].speed = rand() % 5 + 1;
  }
}

void moveCars() {
  for (int i = 0; i < MAX_CARS; i++) {
    switch (cars[i].direction) {
      case 0:
        cars[i].x++;
        break;
      case 1:
        cars[i].x--;
        break;
      case 2:
        cars[i].y++;
        break;
      case 3:
        cars[i].y--;
        break;
    }

    cars[i].x = (cars[i].x + ROAD_LENGTH) % ROAD_LENGTH;
    cars[i].y = (cars[i].y + ROAD_LENGTH) % ROAD_LENGTH;
  }
}

void drawCars() {
  for (int i = 0; i < MAX_CARS; i++) {
    printf("(");
    printf("%d, %d)", cars[i].x, cars[i].y);
    printf(") ");
  }
  printf("\n");
}

int main() {
  initializeCars();
  moveCars();
  drawCars();

  return 0;
}