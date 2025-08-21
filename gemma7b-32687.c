//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: Cryptic
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 10
#define ROAD_LENGTH 100

typedef struct Car {
  int x, y, direction, speed;
} Car;

Car cars[MAX_CARS];

void update_cars() {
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

    if (cars[i].x >= ROAD_LENGTH || cars[i].x <= 0) {
      cars[i].direction *= -1;
    }

    if (cars[i].y >= ROAD_LENGTH || cars[i].y <= 0) {
      cars[i].direction *= -1;
    }
  }
}

int main() {
  srand(time(NULL));

  for (int i = 0; i < MAX_CARS; i++) {
    cars[i].x = rand() % ROAD_LENGTH;
    cars[i].y = rand() % ROAD_LENGTH;
    cars[i].direction = rand() % 4;
    cars[i].speed = rand() % 5 + 1;
  }

  while (1) {
    update_cars();

    for (int i = 0; i < MAX_CARS; i++) {
      printf("Car %d: x = %d, y = %d, direction = %d, speed = %d\n", i + 1, cars[i].x, cars[i].y, cars[i].direction, cars[i].speed);
    }

    sleep(1);
  }
}