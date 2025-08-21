//Gemma-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>

#define MAX_SPEED 10
#define MAX_TURN 90

typedef struct Vehicle {
  int x, y, facing, speed, turn;
} Vehicle;

Vehicle createVehicle() {
  Vehicle v;
  v.x = 0;
  v.y = 0;
  v.facing = 0;
  v.speed = 0;
  v.turn = 0;
  return v;
}

void moveVehicle(Vehicle *v, int direction, int distance) {
  switch (direction) {
    case 0:
      v->x += distance;
      break;
    case 1:
      v->y += distance;
      break;
    case 2:
      v->x -= distance;
      break;
    case 3:
      v->y -= distance;
      break;
  }
}

void turnVehicle(Vehicle *v, int angle) {
  v->facing += angle;
  if (v->facing > MAX_TURN) {
    v->facing = MAX_TURN;
  } else if (v->facing < 0) {
    v->facing = 0;
  }
}

int main() {
  Vehicle myVehicle = createVehicle();

  // Move forward
  moveVehicle(&myVehicle, 0, 10);

  // Turn right
  turnVehicle(&myVehicle, 90);

  // Move backward
  moveVehicle(&myVehicle, 2, 5);

  // Turn left
  turnVehicle(&myVehicle, -90);

  // Stop
  myVehicle.speed = 0;

  // Print final position
  printf("X: %d, Y: %d, Facing: %d\n", myVehicle.x, myVehicle.y, myVehicle.facing);

  return 0;
}