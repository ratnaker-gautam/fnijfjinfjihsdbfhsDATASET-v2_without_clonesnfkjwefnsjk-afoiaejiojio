//Gemma-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: satisfied
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define PI 3.14159

typedef struct Vehicle {
  int x, y, z;
  int speed;
  int direction;
} Vehicle;

Vehicle vehicle;

void update_vehicle() {
  switch (vehicle.direction) {
    case 0:
      vehicle.x++;
      break;
    case 1:
      vehicle.y++;
      break;
    case 2:
      vehicle.z++;
      break;
    case 3:
      vehicle.x--;
      break;
    case 4:
      vehicle.y--;
      break;
    case 5:
      vehicle.z--;
      break;
  }

  vehicle.speed++;

  if (vehicle.speed > 10) {
    vehicle.speed = 10;
  }
}

void handle_remote() {
  int key = getchar();

  switch (key) {
    case 'w':
      vehicle.direction = 0;
      break;
    case 'a':
      vehicle.direction = 3;
      break;
    case 's':
      vehicle.direction = 2;
      break;
    case 'd':
      vehicle.direction = 4;
      break;
    case 'q':
      exit(0);
      break;
  }
}

int main() {
  vehicle.x = 0;
  vehicle.y = 0;
  vehicle.z = 0;
  vehicle.speed = 0;
  vehicle.direction = 0;

  while (1) {
    update_vehicle();
    handle_remote();
    sleep(0.1);
  }

  return 0;
}