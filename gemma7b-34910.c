//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: curious
#include <stdlib.h>
#include <time.h>

#define MAX_CARS 10

struct car {
  int x, y, speed, direction;
  char color;
};

void move_cars(struct car *cars) {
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

    if (cars[i].x >= 10 || cars[i].x <= 0) {
      cars[i].direction ^= 2;
    }

    if (cars[i].y >= 10 || cars[i].y <= 0) {
      cars[i].direction ^= 1;
    }
  }
}

int main() {
  srand(time(NULL));

  struct car cars[MAX_CARS];
  for (int i = 0; i < MAX_CARS; i++) {
    cars[i].x = rand() % 11;
    cars[i].y = rand() % 11;
    cars[i].speed = rand() % 3;
    cars[i].direction = rand() % 4;
    cars[i].color = 'a' + i;
  }

  while (1) {
    move_cars(cars);

    for (int i = 0; i < MAX_CARS; i++) {
      printf("Car %c: (%d, %d) Speed: %d Direction: %d\n", cars[i].color, cars[i].x, cars[i].y, cars[i].speed, cars[i].direction);
    }

    sleep(1);
  }

  return 0;
}