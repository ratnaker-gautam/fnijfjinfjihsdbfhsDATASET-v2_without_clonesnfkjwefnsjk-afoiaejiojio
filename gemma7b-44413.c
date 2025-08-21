//Gemma-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: thoughtful
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define MAX_SPEED 10
#define MAX_ROTATION 90

typedef struct Vehicle {
  int x, y, facing, speed, rotation;
} Vehicle;

Vehicle vehicle;

void initializeVehicle() {
  vehicle.x = 0;
  vehicle.y = 0;
  vehicle.facing = 0;
  vehicle.speed = 0;
  vehicle.rotation = 0;
}

void moveForward() {
  vehicle.speed++;
  if (vehicle.speed > MAX_SPEED) {
    vehicle.speed = MAX_SPEED;
  }
}

void moveRight() {
  vehicle.rotation++;
  if (vehicle.rotation > MAX_ROTATION) {
    vehicle.rotation = MAX_ROTATION;
  }
}

void moveLeft() {
  vehicle.rotation--;
  if (vehicle.rotation < 0) {
    vehicle.rotation = 0;
  }
}

void moveBack() {
  vehicle.speed--;
  if (vehicle.speed < 0) {
    vehicle.speed = 0;
  }
}

void updatePosition() {
  int dx = vehicle.speed * cos(vehicle.rotation * 3.14159 / 180);
  int dy = vehicle.speed * sin(vehicle.rotation * 3.14159 / 180);
  vehicle.x += dx;
  vehicle.y += dy;
}

int main() {
  initializeVehicle();

  while (1) {
    printf("Press a key: ");
    char key = getchar();

    switch (key) {
      case 'w':
        moveForward();
        break;
      case 'a':
        moveLeft();
        break;
      case 's':
        moveBack();
        break;
      case 'd':
        moveRight();
        break;
      default:
        break;
    }

    updatePosition();

    printf("Position: (%d, %d), Facing: %d\n", vehicle.x, vehicle.y, vehicle.facing);
  }

  return 0;
}