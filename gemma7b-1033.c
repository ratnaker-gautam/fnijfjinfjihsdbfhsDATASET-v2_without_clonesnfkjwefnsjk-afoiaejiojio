//Gemma-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SPEED 10

typedef struct Vehicle {
  int x, y;
  int direction;
  int speed;
} Vehicle;

Vehicle createVehicle() {
  Vehicle vehicle;
  vehicle.x = 0;
  vehicle.y = 0;
  vehicle.direction = 0;
  vehicle.speed = 0;
  return vehicle;
}

void moveVehicle(Vehicle *vehicle) {
  switch (vehicle->direction) {
    case 0:
      vehicle->x++;
      break;
    case 1:
      vehicle->y++;
      break;
    case 2:
      vehicle->x--;
      break;
    case 3:
      vehicle->y--;
      break;
  }

  vehicle->speed++;

  if (vehicle->speed >= MAX_SPEED) {
    vehicle->speed = MAX_SPEED;
  }
}

int main() {
  Vehicle vehicle = createVehicle();

  while (1) {
    moveVehicle(&vehicle);

    printf("x: %d, y: %d, direction: %d, speed: %d\n", vehicle.x, vehicle.y, vehicle.direction, vehicle.speed);

    sleep(1);
  }

  return 0;
}