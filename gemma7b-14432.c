//Gemma-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SPEED 5
#define MAX_TURN 30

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

void moveVehicle(Vehicle* v) {
  switch (v->facing) {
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

  v->speed++;

  if (v->speed > MAX_SPEED) {
    v->speed = MAX_SPEED;
  }
}

void turnVehicle(Vehicle* v) {
  v->turn++;

  if (v->turn > MAX_TURN) {
    v->turn = MAX_TURN;
  }

  switch (v->turn) {
    case 0:
      v->facing = 0;
      break;
    case 1:
      v->facing = 1;
      break;
    case 2:
      v->facing = 2;
      break;
    case 3:
      v->facing = 3;
      break;
  }
}

int main() {
  Vehicle v = createVehicle();

  for (int i = 0; i < 10; i++) {
    moveVehicle(&v);
    turnVehicle(&v);
  }

  return 0;
}