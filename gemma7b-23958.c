//Gemma-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SPEED 10
#define MAX_ROTATION 90

typedef struct Vehicle {
  int x, y, direction, speed, rotation;
} Vehicle;

Vehicle createVehicle() {
  Vehicle v;
  v.x = 0;
  v.y = 0;
  v.direction = 0;
  v.speed = 0;
  v.rotation = 0;
  return v;
}

void moveVehicle(Vehicle *v, int direction, int speed) {
  switch (direction) {
    case 0:
      v->x++;
      break;
    case 1:
      v->y++;
      break;
    case 2:
      v->x--;
      break;
    case 3:
      v->y--;
      break;
  }

  v->speed = speed;
  v->direction = direction;
}

void rotateVehicle(Vehicle *v, int rotation) {
  v->rotation = rotation;
  switch (v->rotation) {
    case 0:
      v->direction = 0;
      break;
    case 1:
      v->direction = 1;
      break;
    case 2:
      v->direction = 2;
      break;
    case 3:
      v->direction = 3;
      break;
  }
}

int main() {
  Vehicle v = createVehicle();

  // Simulate remote control commands
  moveVehicle(&v, 1, 5);
  rotateVehicle(&v, 2);
  moveVehicle(&v, 0, 3);
  rotateVehicle(&v, 0);
  moveVehicle(&v, 2, 4);

  // Print the vehicle's position and direction
  printf("X: %d, Y: %d, Direction: %d, Speed: %d, Rotation: %d\n", v.x, v.y, v.direction, v.speed, v.rotation);

  return 0;
}