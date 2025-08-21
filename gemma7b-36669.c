//Gemma-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SPEED 10

typedef struct Vehicle {
  int x;
  int y;
  int direction;
  int speed;
} Vehicle;

Vehicle vehicle;

void move_vehicle() {
  switch (vehicle.direction) {
    case 0:
      vehicle.x++;
      break;
    case 1:
      vehicle.y++;
      break;
    case 2:
      vehicle.x--;
      break;
    case 3:
      vehicle.y--;
      break;
  }

  vehicle.speed--;
  if (vehicle.speed <= 0) {
    vehicle.speed = 0;
  }
}

int main() {
  vehicle.x = 0;
  vehicle.y = 0;
  vehicle.direction = 0;
  vehicle.speed = MAX_SPEED;

  while (1) {
    move_vehicle();
    printf("Position: (%d, %d)\n", vehicle.x, vehicle.y);
    printf("Speed: %d\n", vehicle.speed);

    if (vehicle.speed == 0) {
      printf("Press any key to continue...\n");
      getchar();
    }
  }

  return 0;
}