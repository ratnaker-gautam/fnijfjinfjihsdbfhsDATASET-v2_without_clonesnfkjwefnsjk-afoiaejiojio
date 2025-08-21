//GEMINI-pro DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
  int x;
  int y;
} Point;

typedef struct {
  Point position;
  int speed;
  int direction;
} Vehicle;

void move_vehicle(Vehicle *vehicle, int distance) {
  switch (vehicle->direction) {
    case 0:
      vehicle->position.x += distance;
      break;
    case 1:
      vehicle->position.y += distance;
      break;
    case 2:
      vehicle->position.x -= distance;
      break;
    case 3:
      vehicle->position.y -= distance;
      break;
  }
}

void turn_vehicle(Vehicle *vehicle, int direction) {
  vehicle->direction = direction;
}

void print_vehicle(Vehicle *vehicle) {
  printf("Vehicle is at (%d, %d) facing %d\n", vehicle->position.x, vehicle->position.y, vehicle->direction);
}

int main() {
  srand(time(NULL));

  Vehicle vehicle;
  vehicle.position.x = 0;
  vehicle.position.y = 0;
  vehicle.speed = 1;
  vehicle.direction = 0;

  while (1) {
    int command = rand() % 4;

    switch (command) {
      case 0:
        move_vehicle(&vehicle, vehicle.speed);
        break;
      case 1:
        turn_vehicle(&vehicle, (vehicle.direction + 1) % 4);
        break;
      case 2:
        turn_vehicle(&vehicle, (vehicle.direction - 1 + 4) % 4);
        break;
      case 3:
        vehicle.speed = rand() % 3 + 1;
        break;
    }

    print_vehicle(&vehicle);
  }

  return 0;
}