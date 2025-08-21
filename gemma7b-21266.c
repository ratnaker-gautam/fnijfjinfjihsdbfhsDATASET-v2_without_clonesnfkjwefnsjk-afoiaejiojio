//Gemma-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SPEED 10

typedef struct RemoteControlVehicle {
  int x, y, direction, speed;
} RemoteControlVehicle;

RemoteControlVehicle createVehicle() {
  RemoteControlVehicle vehicle;
  vehicle.x = 0;
  vehicle.y = 0;
  vehicle.direction = 0;
  vehicle.speed = 0;
  return vehicle;
}

void moveVehicle(RemoteControlVehicle *vehicle, int direction, int speed) {
  switch (direction) {
    case 0:
      vehicle->x++;
      break;
    case 1:
      vehicle->x--;
      break;
    case 2:
      vehicle->y++;
      break;
    case 3:
      vehicle->y--;
      break;
  }

  vehicle->speed = speed;
}

int main() {
  RemoteControlVehicle vehicle = createVehicle();

  // Simulate remote control vehicle movement
  moveVehicle(&vehicle, 0, MAX_SPEED);
  moveVehicle(&vehicle, 2, MAX_SPEED);
  moveVehicle(&vehicle, 1, MAX_SPEED);
  moveVehicle(&vehicle, 3, MAX_SPEED);

  // Print vehicle position
  printf("Vehicle position: (%d, %d)\n", vehicle.x, vehicle.y);

  return 0;
}