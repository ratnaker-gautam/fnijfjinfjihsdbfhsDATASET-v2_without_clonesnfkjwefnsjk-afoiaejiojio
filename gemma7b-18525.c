//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: unmistakable
#include <stdlib.h>
#include <time.h>

#define MAX_Cars 10
#define MAX_Speed 5

typedef struct Car {
  int x, y, speed, direction;
} Car;

Car cars[MAX_Cars];

void simulateTrafficFlow() {
  int i;
  for (i = 0; i < MAX_Cars; i++) {
    cars[i].x++;
    switch (cars[i].direction) {
      case 0:
        if (cars[i].x >= MAX_Speed) {
          cars[i].direction = 1;
        }
        break;
      case 1:
        if (cars[i].x >= MAX_Speed) {
          cars[i].direction = 0;
        }
        break;
    }
  }
}

int main() {
  int i;
  srand(time(NULL));

  for (i = 0; i < MAX_Cars; i++) {
    cars[i].x = rand() % MAX_Speed;
    cars[i].y = rand() % MAX_Speed;
    cars[i].speed = rand() % MAX_Speed;
    cars[i].direction = rand() % 2;
  }

  simulateTrafficFlow();

  for (i = 0; i < MAX_Cars; i++) {
    printf("Car %d: x = %d, y = %d, speed = %d, direction = %d\n", i, cars[i].x, cars[i].y, cars[i].speed, cars[i].direction);
  }

  return 0;
}