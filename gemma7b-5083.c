//Gemma-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SPEED 20
#define MAX_ROTATION 30

typedef struct Vehicle {
  int x, y, facing, speed, rotation;
  char status;
} Vehicle;

Vehicle createVehicle() {
  Vehicle vehicle;
  vehicle.x = 0;
  vehicle.y = 0;
  vehicle.facing = 0;
  vehicle.speed = 0;
  vehicle.rotation = 0;
  vehicle.status = 'A';
  return vehicle;
}

void moveVehicle(Vehicle *vehicle, int direction, int power) {
  switch (direction) {
    case 0:
      vehicle->speed = power;
      vehicle->rotation = 0;
      break;
    case 1:
      vehicle->speed = power;
      vehicle->rotation = MAX_ROTATION;
      break;
    case 2:
      vehicle->speed = power;
      vehicle->rotation = -MAX_ROTATION;
      break;
    case 3:
      vehicle->speed = 0;
      vehicle->rotation = 0;
      break;
  }
}

int main() {
  Vehicle vehicle = createVehicle();

  // Simulate remote control commands
  moveVehicle(&vehicle, 1, 10);
  moveVehicle(&vehicle, 0, 5);
  moveVehicle(&vehicle, 2, 7);
  moveVehicle(&vehicle, 3, 0);

  // Display vehicle status
  printf("X: %d, Y: %d, Facing: %d, Speed: %d, Rotation: %d, Status: %c\n", vehicle.x, vehicle.y, vehicle.facing, vehicle.speed, vehicle.rotation, vehicle.status);

  return 0;
}